#include "runtime_node.hpp"
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincred.h>
#include <string>
#include <cstdint>

namespace {
// OpenSSL 3 public OSSL_PARAM ABI. KDF implementation is supplied by the
// separately packaged OpenSSL library, not an in-house password algorithm.
struct Param { const char *key; unsigned int type; void *data; size_t size, used; };
struct Kdf;
struct KdfCtx;
struct CryptoApi {
    HMODULE dll = nullptr;
    Kdf *(*fetch)(void*, const char*, const char*) = nullptr;
    void (*free_kdf)(Kdf*) = nullptr;
    KdfCtx *(*new_ctx)(Kdf*) = nullptr;
    void (*free_ctx)(KdfCtx*) = nullptr;
    int (*derive)(KdfCtx*, unsigned char*, size_t, const Param*) = nullptr;
    Param (*octets)(const char*, void*, size_t) = nullptr;
    Param (*uint_param)(const char*, unsigned int*) = nullptr;
    Param (*end)() = nullptr;
    int (*compare)(const void*, const void*, size_t) = nullptr;
    bool open() {
        if (dll) return true;
        const auto *os=godot::OS::get_singleton();
        auto path = os->has_feature("template") ? os->get_executable_path().get_base_dir().path_join("bin/libcrypto-3-x64.dll") : godot::ProjectSettings::get_singleton()->globalize_path("res://bin/libcrypto-3-x64.dll");
        // Exported projects store native libraries beside the executable.
        if (path.begins_with("res://")) return false;
        auto wide = path.utf16();
        dll = LoadLibraryExW(reinterpret_cast<const wchar_t*>(wide.get_data()), nullptr,
            LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
        if (!dll) return false;
#define SYMBOL(member, symbol) member = reinterpret_cast<decltype(member)>(GetProcAddress(dll, symbol))
        SYMBOL(fetch, "EVP_KDF_fetch"); SYMBOL(free_kdf, "EVP_KDF_free");
        SYMBOL(new_ctx, "EVP_KDF_CTX_new"); SYMBOL(free_ctx, "EVP_KDF_CTX_free");
        SYMBOL(derive, "EVP_KDF_derive"); SYMBOL(octets, "OSSL_PARAM_construct_octet_string");
        SYMBOL(uint_param, "OSSL_PARAM_construct_uint"); SYMBOL(end, "OSSL_PARAM_construct_end");
        SYMBOL(compare, "CRYPTO_memcmp");
#undef SYMBOL
        if (!fetch || !free_kdf || !new_ctx || !free_ctx || !derive || !octets || !uint_param || !end || !compare) {
            FreeLibrary(dll); dll = nullptr; return false;
        }
        return true;
    }
};
CryptoApi api;
}
#endif
namespace godot {
PackedByteArray BOF3RuntimeNode::account_hash(const PackedByteArray &password, const PackedByteArray &salt) {
    PackedByteArray out;
#ifdef _WIN32
    if (password.size() < 6 || password.size() > 128 || salt.size() != 16 || !api.open()) return out;
    Kdf *kdf = api.fetch(nullptr, "ARGON2ID", nullptr);
    if (!kdf) return out;
    KdfCtx *ctx = api.new_ctx(kdf);
    api.free_kdf(kdf);
    if (!ctx) return out;
    unsigned int iter = 3, mem = 65536, lanes = 1, threads = 1;
    Param params[] = {api.octets("pass", const_cast<uint8_t*>(password.ptr()), password.size()),
        api.octets("salt", const_cast<uint8_t*>(salt.ptr()), salt.size()), api.uint_param("iter",&iter),
        api.uint_param("memcost",&mem), api.uint_param("lanes",&lanes), api.uint_param("threads",&threads), api.end()};
    out.resize(32);
    if (api.derive(ctx, out.ptrw(), 32, params) != 1) out.clear();
    api.free_ctx(ctx);
#endif
    return out;
}
bool BOF3RuntimeNode::account_equal(const PackedByteArray &a, const PackedByteArray &b) {
#ifdef _WIN32
    return a.size() == 32 && b.size() == 32 && api.open() && api.compare(a.ptr(), b.ptr(), 32) == 0;
#else
    return false;
#endif
}
bool BOF3RuntimeNode::account_write(const String &path, const PackedByteArray &bytes) {
#ifdef _WIN32
    if (bytes.is_empty() || bytes.size() > 4 * 1024 * 1024) return false;
    auto dest = ProjectSettings::get_singleton()->globalize_path(path).utf16();
    std::wstring target(reinterpret_cast<const wchar_t*>(dest.get_data()));
    std::wstring temp = target + L".writing";
    HANDLE file = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    bool ok = WriteFile(file, bytes.ptr(), static_cast<DWORD>(bytes.size()), &written, nullptr) &&
        written == static_cast<DWORD>(bytes.size()) && FlushFileBuffers(file);
    CloseHandle(file);
    if (ok) ok = MoveFileExW(temp.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
    if (!ok) DeleteFileW(temp.c_str());
    return ok;
#else
    return false;
#endif
}
bool BOF3RuntimeNode::account_token_write(const String &key, const PackedByteArray &token) {
#ifdef _WIN32
    auto name = ("BOF3-ONLINE/" + key).utf16();
    if (token.size() != 32) return false;
    CREDENTIALW cred{};
    cred.Type=CRED_TYPE_GENERIC; cred.TargetName=const_cast<wchar_t*>(reinterpret_cast<const wchar_t*>(name.get_data()));
    cred.CredentialBlobSize=32; cred.CredentialBlob=const_cast<unsigned char*>(token.ptr()); cred.Persist=CRED_PERSIST_LOCAL_MACHINE;
    return CredWriteW(&cred,0)!=FALSE;
#else
    return false;
#endif
}
PackedByteArray BOF3RuntimeNode::account_token_read(const String &key) {
    PackedByteArray out;
#ifdef _WIN32
    auto name = ("BOF3-ONLINE/" + key).utf16(); PCREDENTIALW cred=nullptr;
    if (CredReadW(reinterpret_cast<const wchar_t*>(name.get_data()), CRED_TYPE_GENERIC,0,&cred)) {
        if (cred->CredentialBlobSize==32) { out.resize(32); memcpy(out.ptrw(),cred->CredentialBlob,32); }
        CredFree(cred);
    }
#endif
    return out;
}
void BOF3RuntimeNode::account_token_forget(const String &key) {
#ifdef _WIN32
    auto name=("BOF3-ONLINE/" + key).utf16();
    CredDeleteW(reinterpret_cast<const wchar_t*>(name.get_data()),CRED_TYPE_GENERIC,0);
#endif
}
}
