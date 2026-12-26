/* A minimal MemeString plugin, compiled as its own shared library so that
 * import_from_dll / export_into_dll cross a real module boundary.
 *
 * The plugin embeds its own static copy of the C core library (the
 * mmpp_dll_plugin_runtime target) so the host and plugin use independent
 * MemeString runtimes.  This file deliberately uses only the C API so the
 * plugin does not drag in a separate static C++ runtime that would make
 * unloading the DLL unsafe.
 *
 * Exported entry points follow the usage pattern in AGENTS.md: only plain C
 * structs (mmstrstk_t / mmbufstk_t / mmvarstk_t / mmvtsstk_t) cross the ABI.
 */

#include <meme/string.h>
#include <meme/buffer.h>
#include <meme/variant.h>
#include <meme/varts_fwd.h>

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#  define MMPP_PLUGIN_EXPORT __declspec(dllexport)
#else
#  define MMPP_PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

static const char kPluginText[] =
    "plugin_payload_0123456789012345678901234567890123456789"
    "0123456789012345678901234567890123456789";

static const char kRoundtripSuffix[] = "_from_plugin";

struct plugin_user_payload
{
    char*  data;
    size_t size;
};

static void plugin_user_payload_destruct(void* _object)
{
    struct plugin_user_payload* payload = (struct plugin_user_payload*)_object;
    if (payload == NULL)
        return;
    free(payload->data);
    free(payload);
}

static const char* plugin_user_payload_data(const void* _object)
{
    return ((const struct plugin_user_payload*)_object)->data;
}

static size_t plugin_user_payload_size(const void* _object)
{
    return ((const struct plugin_user_payload*)_object)->size;
}

/* Fills a caller-provided stack object with the plugin's own string. */
MMPP_PLUGIN_EXPORT int plugin_make_string(mmstrstk_t* _out, mmint_t _struct_size)
{
    if (_out == NULL || _struct_size <= 0)
        return -1;

    return MemeStringStack_initByU8bytes(
        _out, (size_t)_struct_size,
        (const mmbyte_t*)kPluginText,
        (mmint_t)strlen(kPluginText));
}

/* Creates a plugin-owned large string so the host can import it and release
 * the raw stack object while the plugin is still mapped. */
MMPP_PLUGIN_EXPORT int plugin_make_large_string(mmstrstk_t* _out, mmint_t _struct_size)
{
    if (_out == NULL || _struct_size <= 0)
        return -1;

    return MemeStringStack_initByU8bytesAndType(
        _out, (size_t)_struct_size,
        (const mmbyte_t*)kPluginText,
        (mmint_t)strlen(kPluginText),
        MemeString_StorageType_large);
}

/* Creates a plugin-owned user-storage string.  Its payload is large enough for
 * initTakeOverUserObject to keep user storage on 64-bit builds. */
MMPP_PLUGIN_EXPORT int plugin_make_user_string(mmstrstk_t* _out, mmint_t _struct_size)
{
    struct plugin_user_payload* payload;
    int rc;

    if (_out == NULL || _struct_size <= 0)
        return -1;

    payload = (struct plugin_user_payload*)malloc(sizeof(struct plugin_user_payload));
    if (payload == NULL)
        return -1;

    payload->size = 320;
    payload->data = (char*)malloc(payload->size);
    if (payload->data == NULL) {
        free(payload);
        return -1;
    }
    memset(payload->data, 'u', payload->size);

    rc = MemeStringStack_initTakeOverUserObject(
        _out, (size_t)_struct_size,
        payload,
        plugin_user_payload_destruct,
        plugin_user_payload_data,
        plugin_user_payload_size);
    if (rc != 0) {
        plugin_user_payload_destruct(payload);
        return -1;
    }
    return 0;
}

MMPP_PLUGIN_EXPORT int plugin_make_binary_buffer(mmbufstk_t* out, mmint_t size)
{
    const mmbyte_t bytes[] = { 0, 0xFF, 'A', 0, 0x80 };
    return MemeBufferStack_initByBytes(out, size, bytes, sizeof(bytes));
}

/* The nested string has callbacks in this module. They must all be released
 * before unloading it, even when importing the outer timestamped value. */
MMPP_PLUGIN_EXPORT int plugin_make_user_varts(mmvtsstk_t* out, mmint_t size)
{
    mmstrstk_t text;
    int rc;
    if (size != MMVTS__OBJ_SIZE || plugin_make_user_string(&text, MMSTR__OBJ_SIZE))
        return -1;
    out->ts = 1700000000123LL;
    out->userdata = 0xF9;
    rc = MemeVariantStack_initByString(&out->var, MMVAR__OBJ_SIZE, (mmstr_cptr_t)&text);
    MemeStringStack_unInit(&text, MMSTR__OBJ_SIZE);
    return rc;
}

/* Accepts a host-produced string, deep-copies it into the plugin, and reports
 * the length the plugin sees.  Returns -1 when the payload does not match. */
MMPP_PLUGIN_EXPORT int plugin_check_string(const mmstrstk_t* _s, mmint_t _struct_size)
{
    mmstrstk_t imported;
    size_t expected_len;
    int ok;
    int rc;

    (void)_struct_size;
    if (_s == NULL)
        return -1;

    rc = MemeStringStack_initByU8bytes(
        &imported, MMSTR__OBJ_SIZE,
        MemeString_byteData((mmstr_cptr_t)(const void*)_s),
        MemeString_byteSize((mmstr_cptr_t)(const void*)_s));
    if (rc != 0)
        return -1;

    expected_len = strlen(kPluginText);
    ok = MemeString_byteSize((mmstr_cptr_t)&imported) == (mmint_t)expected_len &&
        memcmp(MemeString_byteData((mmstr_cptr_t)&imported), kPluginText, expected_len) == 0;
    MemeStringStack_unInit(&imported, MMSTR__OBJ_SIZE);
    return ok ? (int)expected_len : -1;
}

/* Generic host -> plugin echo: the plugin imports the caller's string, verifies
 * it byte-for-byte against a caller-supplied expectation, and reports the length
 * it saw.  Returns -1 on mismatch. */
MMPP_PLUGIN_EXPORT int plugin_echo_verify(
    const mmstrstk_t* _s, mmint_t _struct_size,
    const char* _expected, mmint_t _expected_len)
{
    mmstrstk_t imported;
    mmint_t imported_size;
    int ok;
    int rc;

    (void)_struct_size;
    if (_s == NULL || _expected == NULL || _expected_len < 0)
        return -1;

    rc = MemeStringStack_initByU8bytes(
        &imported, MMSTR__OBJ_SIZE,
        MemeString_byteData((mmstr_cptr_t)(const void*)_s),
        MemeString_byteSize((mmstr_cptr_t)(const void*)_s));
    if (rc != 0)
        return -1;

    imported_size = MemeString_byteSize((mmstr_cptr_t)&imported);
    ok = imported_size == _expected_len &&
        memcmp(MemeString_byteData((mmstr_cptr_t)&imported),
               _expected, (size_t)_expected_len) == 0;
    MemeStringStack_unInit(&imported, MMSTR__OBJ_SIZE);
    return ok ? (int)imported_size : -1;
}

/* Round-trips a string through the plugin: import it, mutate the plugin-side
 * copy, export it back into the caller's stack object.  The host's original
 * must stay untouched. */
MMPP_PLUGIN_EXPORT int plugin_roundtrip_string(
    const mmstrstk_t* _s, mmint_t _in_size,
    mmstrstk_t* _out, mmint_t _out_size)
{
    size_t source_size;
    size_t suffix_len;
    size_t total;
    char* buffer;
    int rc;

    (void)_in_size;
    if (_out == NULL || _out_size <= 0)
        return -1;

    if (_s == NULL)
        return MemeStringStack_init(_out, (size_t)_out_size);

    source_size = (size_t)MemeString_byteSize((mmstr_cptr_t)(const void*)_s);
    suffix_len = strlen(kRoundtripSuffix);
    total = source_size + suffix_len;
    buffer = (char*)malloc(total + 1);
    if (buffer == NULL)
        return -1;
    memcpy(buffer,
           MemeString_byteData((mmstr_cptr_t)(const void*)_s),
           source_size);
    memcpy(buffer + source_size, kRoundtripSuffix, suffix_len);
    buffer[total] = '\0';

    rc = MemeStringStack_initByU8bytes(
        _out, (size_t)_out_size,
        (const mmbyte_t*)buffer,
        (mmint_t)total);
    free(buffer);
    return rc == 0 ? 0 : -1;
}

/* Returns an address belonging to this plugin's private MemeString runtime.
 * The host compares it with its own runtime symbol to prove the two modules do
 * not share the same implementation image. */
MMPP_PLUGIN_EXPORT const void* plugin_runtime_identity(void)
{
    return (const void*)(void*)&MemeString_isEmpty;
}

/* Explicit plugin-side release for a raw stack object produced by this plugin. */
MMPP_PLUGIN_EXPORT int plugin_release_string(mmstrstk_t* _s, mmint_t _struct_size)
{
    if (_s == NULL || _struct_size <= 0)
        return -1;
    return MemeStringStack_unInit(_s, (size_t)_struct_size);
}
