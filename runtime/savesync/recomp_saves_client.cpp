// The recomp-saves client (recomp_saves_client.h), shared by the ports.
#include "recomp_saves_client.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <memory>
#include <utility>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <io.h>
#include <windows.h>
#ifdef _MSC_VER
#pragma comment(lib, "ws2_32.lib")
#endif
#else
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <cerrno>
#endif

namespace recomp_saves {
namespace {

// --- JSON: just what the server's replies and the two small files need ----------------------
struct Json {
    enum Type { Null, Bool, Number, String, Array, Object } type = Null;
    bool b = false;
    bool integer = false;  // a number without a fraction or exponent
    int64_t i = 0;
    double d = 0;
    std::string s;
    std::vector<Json> items;
    std::vector<std::pair<std::string, Json>> members;

    bool is_object() const { return type == Object; }
    const Json* get(const char* key) const {
        if (type != Object) return nullptr;
        for (const auto& m : members)
            if (m.first == key) return &m.second;
        return nullptr;
    }
    bool contains(const char* key) const { return get(key) != nullptr; }
    const Json& operator[](const char* key) const {
        static const Json none;
        const Json* j = get(key);
        return j ? *j : none;
    }
};

struct JsonParser {
    const std::string& t;
    size_t p = 0;
    int depth = 0;

    void ws() {
        while (p < t.size() && (t[p] == ' ' || t[p] == '\t' || t[p] == '\n' || t[p] == '\r')) p++;
    }
    bool lit(const char* w) {
        const size_t n = strlen(w);
        if (t.compare(p, n, w) != 0) return false;
        p += n;
        return true;
    }
    static void utf8(std::string& out, uint32_t c) {
        if (c < 0x80) {
            out += char(c);
        } else if (c < 0x800) {
            out += char(0xC0 | (c >> 6));
            out += char(0x80 | (c & 0x3F));
        } else if (c < 0x10000) {
            out += char(0xE0 | (c >> 12));
            out += char(0x80 | ((c >> 6) & 0x3F));
            out += char(0x80 | (c & 0x3F));
        } else {
            out += char(0xF0 | (c >> 18));
            out += char(0x80 | ((c >> 12) & 0x3F));
            out += char(0x80 | ((c >> 6) & 0x3F));
            out += char(0x80 | (c & 0x3F));
        }
    }
    bool hex4(uint32_t& v) {
        if (p + 4 > t.size()) return false;
        v = 0;
        for (int k = 0; k < 4; k++) {
            const char c = t[p++];
            v <<= 4;
            if (c >= '0' && c <= '9') v |= uint32_t(c - '0');
            else if (c >= 'a' && c <= 'f') v |= uint32_t(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') v |= uint32_t(c - 'A' + 10);
            else return false;
        }
        return true;
    }
    bool string(std::string& out) {
        if (p >= t.size() || t[p] != '"') return false;
        p++;
        while (p < t.size()) {
            const char c = t[p++];
            if (c == '"') return true;
            if (uint8_t(c) < 0x20) return false;
            if (c != '\\') {
                out += c;
                continue;
            }
            if (p >= t.size()) return false;
            const char e = t[p++];
            switch (e) {
            case '"': out += '"'; break;
            case '\\': out += '\\'; break;
            case '/': out += '/'; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'n': out += '\n'; break;
            case 'r': out += '\r'; break;
            case 't': out += '\t'; break;
            case 'u': {
                uint32_t c1;
                if (!hex4(c1)) return false;
                if (c1 >= 0xD800 && c1 < 0xDC00 && t.compare(p, 2, "\\u") == 0) {
                    p += 2;
                    uint32_t c2;
                    if (!hex4(c2) || c2 < 0xDC00 || c2 >= 0xE000) return false;
                    c1 = 0x10000 + ((c1 - 0xD800) << 10) + (c2 - 0xDC00);
                }
                utf8(out, c1);
                break;
            }
            default: return false;
            }
        }
        return false;
    }
    bool value(Json& v) {
        if (++depth > 64) return false;
        ws();
        bool ok = false;
        if (p >= t.size()) {
        } else if (t[p] == '{') {
            p++;
            v.type = Json::Object;
            ws();
            if (p < t.size() && t[p] == '}') {
                p++;
                ok = true;
            } else {
                for (;;) {
                    ws();
                    std::pair<std::string, Json> m;
                    if (!string(m.first)) break;
                    ws();
                    if (p >= t.size() || t[p++] != ':' || !value(m.second)) break;
                    v.members.push_back(std::move(m));
                    ws();
                    if (p < t.size() && t[p] == ',') {
                        p++;
                        continue;
                    }
                    ok = p < t.size() && t[p++] == '}';
                    break;
                }
            }
        } else if (t[p] == '[') {
            p++;
            v.type = Json::Array;
            ws();
            if (p < t.size() && t[p] == ']') {
                p++;
                ok = true;
            } else {
                for (;;) {
                    Json item;
                    if (!value(item)) break;
                    v.items.push_back(std::move(item));
                    ws();
                    if (p < t.size() && t[p] == ',') {
                        p++;
                        continue;
                    }
                    ok = p < t.size() && t[p++] == ']';
                    break;
                }
            }
        } else if (t[p] == '"') {
            v.type = Json::String;
            ok = string(v.s);
        } else if (lit("true")) {
            v.type = Json::Bool;
            v.b = ok = true;
        } else if (lit("false")) {
            v.type = Json::Bool;
            ok = true;
        } else if (lit("null")) {
            ok = true;
        } else if (t[p] == '-' || (t[p] >= '0' && t[p] <= '9')) {
            const size_t start = p;
            if (t[p] == '-') p++;
            while (p < t.size() && t[p] >= '0' && t[p] <= '9') p++;
            bool frac = false;
            while (p < t.size() && (t[p] == '.' || t[p] == 'e' || t[p] == 'E' || t[p] == '+' || t[p] == '-' ||
                                    (t[p] >= '0' && t[p] <= '9'))) {
                frac = true;
                p++;
            }
            const std::string n = t.substr(start, p - start);
            v.type = Json::Number;
            v.integer = !frac;
            v.d = strtod(n.c_str(), nullptr);
            v.i = frac ? int64_t(v.d) : int64_t(strtoll(n.c_str(), nullptr, 10));
            ok = n != "-";
        }
        depth--;
        return ok;
    }
};

// an object, array, ... or Null when the text is not JSON
Json parse(const std::string& body) {
    Json v;
    JsonParser jp{body};
    if (!jp.value(v)) return Json();
    jp.ws();
    return jp.p == body.size() ? v : Json();
}

std::string jsonQuote(const std::string& s) {
    std::string out = "\"";
    for (const unsigned char c : s) {
        if (c == '"' || c == '\\') {
            out += '\\';
            out += char(c);
        } else if (c < 0x20) {
            char buf[8];
            snprintf(buf, sizeof buf, "\\u%04x", c);
            out += buf;
        } else {
            out += char(c);
        }
    }
    return out + "\"";
}

#ifdef _WIN32
std::wstring wide(const std::string& s) {
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n), L'\0');
    if (n) MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), n);
    return w;
}
FILE* openFile(const std::string& path, const wchar_t* mode) { return _wfopen(wide(path).c_str(), mode); }
#define RS_MODE(m) L##m
#else
FILE* openFile(const std::string& path, const char* mode) { return fopen(path.c_str(), mode); }
#define RS_MODE(m) m
#endif

// --- SHA-256 (FIPS 180-4) ---------------------------------------------------------------------
struct Sha256 {
    uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    uint8_t buf[64] = {};
    size_t used = 0;
    uint64_t total = 0;

    static uint32_t rotr(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }
    void block(const uint8_t* p) {
        static const uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
        uint32_t w[64];
        for (int i = 0; i < 16; i++)
            w[i] = uint32_t(p[i * 4]) << 24 | uint32_t(p[i * 4 + 1]) << 16 | uint32_t(p[i * 4 + 2]) << 8 | p[i * 4 + 3];
        for (int i = 16; i < 64; i++) {
            const uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
        for (int i = 0; i < 64; i++) {
            const uint32_t t1 = hh + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) + ((e & f) ^ (~e & g)) + k[i] + w[i];
            const uint32_t t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
            hh = g;
            g = f;
            f = e;
            e = d + t1;
            d = c;
            c = b;
            b = a;
            a = t1 + t2;
        }
        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
        h[5] += f;
        h[6] += g;
        h[7] += hh;
    }
    void update(const uint8_t* p, size_t n) {
        total += n;
        while (n) {
            const size_t take = std::min(n, sizeof buf - used);
            memcpy(buf + used, p, take);
            used += take;
            p += take;
            n -= take;
            if (used == sizeof buf) {
                block(buf);
                used = 0;
            }
        }
    }
    std::string hex() {
        const uint64_t bits = total * 8;
        const uint8_t one = 0x80, zero = 0;
        update(&one, 1);
        while (used != 56) update(&zero, 1);
        uint8_t len[8];
        for (int i = 0; i < 8; i++) len[i] = uint8_t(bits >> (56 - 8 * i));
        update(len, 8);
        static const char digits[] = "0123456789abcdef";
        std::string out;
        for (const uint32_t v : h)
            for (int s = 28; s >= 0; s -= 4) out += digits[(v >> s) & 15];
        return out;
    }
};

// --- zip (stored entries only) ----------------------------------------------------------------
uint32_t crc32(const std::string& data) {
    static uint32_t table[256];
    static const bool ready = [] {
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            table[i] = c;
        }
        return true;
    }();
    (void)ready;
    uint32_t c = 0xFFFFFFFFu;
    for (const unsigned char b : data) c = table[(c ^ b) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}

void put16(std::string& s, uint32_t v) {
    s += char(v & 0xFF);
    s += char((v >> 8) & 0xFF);
}
void put32(std::string& s, uint32_t v) {
    put16(s, v & 0xFFFF);
    put16(s, v >> 16);
}
uint32_t get16(const std::string& s, size_t at) { return uint32_t(uint8_t(s[at])) | uint32_t(uint8_t(s[at + 1])) << 8; }
uint32_t get32(const std::string& s, size_t at) { return get16(s, at) | get16(s, at + 2) << 16; }

constexpr uint32_t kLocalSig = 0x04034b50, kCentralSig = 0x02014b50, kEndSig = 0x06054b50;
constexpr uint32_t kDosTime = 0, kDosDate = (1 << 5) | 1;  // 1980-01-01 00:00: the same bytes for the same files
constexpr uint32_t kUtf8Names = 0x0800;

bool safeName(const std::string& n) {
    if (n.empty() || n.size() > 255 || n.find_first_of(std::string("\\:\0", 3)) != std::string::npos) return false;
    for (size_t start = 0;;) {
        const size_t end = n.find('/', start);
        const std::string part = n.substr(start, end == std::string::npos ? std::string::npos : end - start);
        if (part.empty() || part == "." || part == "..") return false;
        if (end == std::string::npos) return true;
        start = end + 1;
    }
}

// --- json -------------------------------------------------------------------------------------
std::string str(const Json& j, const char* key) {
    const Json* v = j.get(key);
    return v && v->type == Json::String ? v->s : std::string();
}
int64_t num(const Json& j, const char* key) {
    const Json* v = j.get(key);
    return v && v->type == Json::Number && v->integer ? v->i : 0;
}
Revision revision(const Json& j) {
    Revision r;
    if (!j.is_object()) return r;
    r.rev = int(num(j, "rev"));
    r.size = uint64_t(std::max<int64_t>(0, num(j, "size")));
    r.sha256 = str(j, "sha256");
    r.device = str(j, "device");
    r.uploaded = str(j, "uploaded");
    r.note = str(j, "note");
    r.portVersion = str(j, "port_version");
    return r;
}

std::string percentEncode(const std::string& s) {
    static const char digits[] = "0123456789ABCDEF";
    std::string out;
    for (const unsigned char c : s) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out += char(c);
        } else {
            out += '%';
            out += digits[c >> 4];
            out += digits[c & 15];
        }
    }
    return out;
}

}  // namespace

// --- files ------------------------------------------------------------------------------------
bool readFile(const std::string& path, std::string& out) {
    out.clear();
#ifdef _WIN32
    // shared for writing and deleting: a game that saves by renaming a new file over this one
    // while it is being read must not fail (the read is checked and retried instead)
    const HANDLE h = CreateFileW(wide(path).c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                 nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    char buf[65536];
    bool ok = true;
    for (;;) {
        DWORD n = 0;
        if (!ReadFile(h, buf, sizeof buf, &n, nullptr)) {
            ok = false;
            break;
        }
        if (n == 0) break;
        out.append(buf, n);
    }
    CloseHandle(h);
    return ok;
#else
    FILE* f = openFile(path, RS_MODE("rb"));
    if (!f) return false;
    char buf[65536];
    for (size_t n; (n = fread(buf, 1, sizeof buf, f)) > 0;) out.append(buf, n);
    const bool ok = !ferror(f);
    fclose(f);
    return ok;
#endif
}

bool writeFileAtomic(const std::string& path, const std::string& data) {
    const std::string tmp = path + ".sync-tmp";
    FILE* f = openFile(tmp, RS_MODE("wb"));
    if (!f) return false;
    bool ok = fwrite(data.data(), 1, data.size(), f) == data.size() && fflush(f) == 0;
#ifdef _WIN32
    ok = ok && _commit(_fileno(f)) == 0;
#else
    ok = ok && fsync(fileno(f)) == 0;
#endif
    ok = fclose(f) == 0 && ok;
#ifdef _WIN32
    ok = ok && MoveFileExW(wide(tmp).c_str(), wide(path).c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
    if (!ok) DeleteFileW(wide(tmp).c_str());
#else
    ok = ok && rename(tmp.c_str(), path.c_str()) == 0;
    if (!ok) unlink(tmp.c_str());
#endif
    return ok;
}

std::string sha256Hex(const std::string& data) {
    Sha256 s;
    s.update(reinterpret_cast<const uint8_t*>(data.data()), data.size());
    return s.hex();
}

// --- bundles ----------------------------------------------------------------------------------
std::string makeBundle(std::vector<BundleFile> files) {
    std::sort(files.begin(), files.end(), [](const BundleFile& a, const BundleFile& b) { return a.name < b.name; });
    std::string zip, central;
    for (const BundleFile& f : files) {
        const uint32_t crc = crc32(f.data), size = uint32_t(f.data.size()), offset = uint32_t(zip.size());
        put32(zip, kLocalSig);
        put16(zip, 20);  // version needed: 2.0
        put16(zip, kUtf8Names);
        put16(zip, 0);  // stored
        put16(zip, kDosTime);
        put16(zip, kDosDate);
        put32(zip, crc);
        put32(zip, size);
        put32(zip, size);
        put16(zip, uint32_t(f.name.size()));
        put16(zip, 0);  // no extra field
        zip += f.name;
        zip += f.data;

        put32(central, kCentralSig);
        put16(central, 20);  // made by
        put16(central, 20);  // needed
        put16(central, kUtf8Names);
        put16(central, 0);
        put16(central, kDosTime);
        put16(central, kDosDate);
        put32(central, crc);
        put32(central, size);
        put32(central, size);
        put16(central, uint32_t(f.name.size()));
        put16(central, 0);  // extra
        put16(central, 0);  // comment
        put16(central, 0);  // disk
        put16(central, 0);  // internal attributes
        put32(central, 0);  // external attributes
        put32(central, offset);
        central += f.name;
    }
    const uint32_t centralAt = uint32_t(zip.size());
    zip += central;
    put32(zip, kEndSig);
    put16(zip, 0);
    put16(zip, 0);
    put16(zip, uint32_t(files.size()));
    put16(zip, uint32_t(files.size()));
    put32(zip, uint32_t(central.size()));
    put32(zip, centralAt);
    put16(zip, 0);  // comment
    return zip;
}

bool readBundle(const std::string& zip, std::vector<BundleFile>& files, std::string& err) {
    files.clear();
    if (zip.size() < 22) {
        err = "not a save bundle (too short)";
        return false;
    }
    size_t end = std::string::npos;
    for (size_t at = zip.size() - 22;; at--) {
        if (get32(zip, at) == kEndSig) {
            end = at;
            break;
        }
        if (at == 0 || zip.size() - at > 22 + 65535) break;
    }
    if (end == std::string::npos) {
        err = "not a save bundle (no zip directory)";
        return false;
    }
    const uint32_t count = get16(zip, end + 10), centralSize = get32(zip, end + 12), centralAt = get32(zip, end + 16);
    if (uint64_t(centralAt) + centralSize > end) {
        err = "damaged save bundle (directory out of range)";
        return false;
    }
    size_t p = centralAt;
    for (uint32_t i = 0; i < count; i++) {
        if (p + 46 > end || get32(zip, p) != kCentralSig) {
            err = "damaged save bundle (directory entry)";
            return false;
        }
        const uint32_t method = get16(zip, p + 10), crc = get32(zip, p + 16), csize = get32(zip, p + 20),
                       usize = get32(zip, p + 24), nameLen = get16(zip, p + 28), extraLen = get16(zip, p + 30),
                       commentLen = get16(zip, p + 32), local = get32(zip, p + 42);
        if (p + 46 + nameLen > end) {
            err = "damaged save bundle (name out of range)";
            return false;
        }
        BundleFile f;
        f.name = zip.substr(p + 46, nameLen);
        p += 46 + nameLen + extraLen + commentLen;
        if (method != 0 || csize != usize) {
            err = "save bundle entry " + f.name + " is compressed (not made by a recomp port)";
            return false;
        }
        if (!safeName(f.name)) {
            err = "save bundle entry has a name that is not allowed: " + f.name;
            return false;
        }
        if (uint64_t(local) + 30 > zip.size() || get32(zip, local) != kLocalSig) {
            err = "damaged save bundle (file header of " + f.name + ")";
            return false;
        }
        const uint64_t dataAt = uint64_t(local) + 30 + get16(zip, local + 26) + get16(zip, local + 28);
        if (dataAt + csize > centralAt) {
            err = "damaged save bundle (data of " + f.name + " out of range)";
            return false;
        }
        f.data = zip.substr(size_t(dataAt), csize);
        if (crc32(f.data) != crc) {
            err = "damaged save bundle (" + f.name + " fails its CRC)";
            return false;
        }
        files.push_back(std::move(f));
    }
    return true;
}

// --- config and state -------------------------------------------------------------------------
bool loadConfig(const std::string& path, Config& out, std::string& err) {
    std::string text;
    if (!readFile(path, text)) {
        err = "cannot read it";
        return false;
    }
    const Json j = parse(text);
    if (!j.is_object()) {
        err = "it is not a JSON object";
        return false;
    }
    out.url = str(j, "url");
    out.token = str(j, "token");
    out.device = str(j, "device");
    while (!out.url.empty() && out.url.back() == '/') out.url.pop_back();
    if (out.url.rfind("http://", 0) != 0 && out.url.rfind("https://", 0) != 0) {
        err = "\"url\" must be the server's address, like http://192.168.1.2:42420";
        return false;
    }
    if (out.token.empty()) {
        err = "\"token\" is missing (the server prints one with add-device)";
        return false;
    }
    return true;
}

SyncState loadState(const std::string& path) {
    SyncState s;
    std::string text;
    if (!readFile(path, text)) return s;
    const Json j = parse(text);
    if (!j.is_object()) return s;
    s.rev = int(num(j, "rev"));
    s.sha256 = str(j, "sha256");
    return s;
}

bool saveState(const std::string& path, const SyncState& s) {
    return writeFileAtomic(path, "{\n \"rev\": " + std::to_string(s.rev) + ",\n \"sha256\": " + jsonQuote(s.sha256) + "\n}\n");
}

// --- the server -------------------------------------------------------------------------------
const char* statusName(Status s) {
    switch (s) {
    case Status::Ok: return "ok";
    case Status::Created: return "created";
    case Status::Unchanged: return "unchanged";
    case Status::NotFound: return "not found";
    case Status::Conflict: return "conflict";
    case Status::Unauthorized: return "unauthorized";
    case Status::Offline: return "offline";
    case Status::Error: return "error";
    }
    return "?";
}

namespace {
// what every reply can mean, for the codes a call does not handle itself
Status failure(const Config& c, const HttpResponse& r, std::string& err) {
    if (!r.ok) {
        err = "no connection to " + c.url;
        return Status::Offline;
    }
    const Json j = parse(r.body);
    const std::string message = j.is_object() ? str(j, "message") : std::string();
    if (r.status == 401) {
        err = "the server does not know this device's token";
        return Status::Unauthorized;
    }
    err = "the server answered " + std::to_string(r.status) + (message.empty() ? "" : ": " + message);
    if (!j.is_object()) err += " (is " + c.url + " a recomp-saves server?)";
    return Status::Error;
}
std::string setUrl(const Config& c, const std::string& game, const std::string& set) {
    return c.url + "/v1/saves/" + game + "/" + set;
}
}  // namespace

Status Server::head(const std::string& game, const std::string& set, Revision& out, std::string& err) const {
    out = Revision{};
    const HttpResponse r = http({setUrl(config, game, set) + "?limit=1", "", {"Authorization: Bearer " + config.token}});
    if (r.ok && r.status == 200) {
        const Json j = parse(r.body);
        out = revision(j["head"]);
        if (out.rev > 0 && out.sha256.size() == 64) return Status::Ok;
        err = "the server's answer has no revision in it";
        return Status::Error;
    }
    if (r.ok && r.status == 404) {
        const Json j = parse(r.body);
        if (j.is_object() && str(j, "error") == "no_saves") return Status::NotFound;
    }
    return failure(config, r, err);
}

Status Server::download(const std::string& game, const std::string& set, const Revision& rev, std::string& bundle,
                        std::string& err) const {
    bundle.clear();
    const HttpResponse r =
        http({setUrl(config, game, set) + "/" + std::to_string(rev.rev), "", {"Authorization: Bearer " + config.token}});
    if (r.ok && r.status == 200) {
        if (sha256Hex(r.body) != rev.sha256) {
            err = "the download of revision " + std::to_string(rev.rev) + " is damaged (its SHA-256 does not match)";
            return Status::Error;
        }
        bundle = r.body;
        return Status::Ok;
    }
    if (r.ok && r.status == 404) {
        err = "the server no longer keeps revision " + std::to_string(rev.rev);
        return Status::NotFound;
    }
    return failure(config, r, err);
}

Status Server::upload(const std::string& game, const std::string& set, const std::string& bundle, int base, bool force,
                      const std::string& note, Revision& head, std::string& err) const {
    head = Revision{};
    HttpRequest req;
    req.url = setUrl(config, game, set) + "?base=" + std::to_string(std::max(0, base)) + (force ? "&force=1" : "");
    req.body = bundle;
    req.headers = {"Authorization: Bearer " + config.token, "X-Sha256: " + sha256Hex(bundle),
                   "X-Client-Time: " + utcNow()};
    if (!portVersion.empty()) req.headers.push_back("X-Port-Version: " + portVersion);
    if (!note.empty()) req.headers.push_back("X-Note: " + percentEncode(note));
    const HttpResponse r = http(req);
    if (r.ok && (r.status == 201 || r.status == 200 || r.status == 409)) {
        const Json j = parse(r.body);
        if (j.is_object() && j.contains("head")) head = revision(j["head"]);
        if (r.status == 409) return Status::Conflict;
        if (head.rev > 0) return r.status == 201 ? Status::Created : Status::Unchanged;
        err = "the server's answer has no revision in it";
        return Status::Error;
    }
    return failure(config, r, err);
}

// --- what to do before the game starts --------------------------------------------------------
const char* planName(Plan p) {
    switch (p) {
    case Plan::InSync: return "in sync";
    case Plan::Upload: return "upload";
    case Plan::Download: return "download";
    case Plan::Conflict: return "conflict";
    case Plan::Nothing: return "nothing saved";
    }
    return "?";
}

Plan plan(const std::string& localSha, const SyncState& state, const Revision* server) {
    if (!server || server->rev <= 0) return localSha.empty() ? Plan::Nothing : Plan::Upload;
    if (localSha.empty()) return Plan::Download;
    if (localSha == server->sha256) return Plan::InSync;
    if (server->rev == state.rev) return Plan::Upload;  // nobody else uploaded since this device's last sync
    if (state.rev > 0 && localSha == state.sha256) return Plan::Download;  // this device has not changed it since
    return Plan::Conflict;  // both changed it (or this device never synced and has a save of its own)
}

// --- times ------------------------------------------------------------------------------------
std::string localTime(const std::string& utc) {
    struct tm t = {};
    if (sscanf(utc.c_str(), "%d-%d-%dT%d:%d:%dZ", &t.tm_year, &t.tm_mon, &t.tm_mday, &t.tm_hour, &t.tm_min,
               &t.tm_sec) != 6)
        return utc;
    t.tm_year -= 1900;
    t.tm_mon -= 1;
#ifdef _WIN32
    const time_t when = _mkgmtime(&t);
#else
    const time_t when = timegm(&t);
#endif
    if (when == time_t(-1)) return utc;
    struct tm local = {};
#ifdef _WIN32
    localtime_s(&local, &when);
#else
    localtime_r(&when, &local);
#endif
    char buf[32];
    strftime(buf, sizeof buf, "%Y-%m-%d %H:%M", &local);
    return buf;
}

std::string utcNow() {
    const time_t now = time(nullptr);
    struct tm t = {};
#ifdef _WIN32
    gmtime_s(&t, &now);
#else
    gmtime_r(&now, &t);
#endif
    char buf[32];
    strftime(buf, sizeof buf, "%Y-%m-%dT%H:%M:%SZ", &t);
    return buf;
}

// --- the built-in HTTP client -------------------------------------------------------------------
namespace {
#ifdef _WIN32
using Sock = SOCKET;
const Sock kNoSock = INVALID_SOCKET;
void closeSock(Sock s) { closesocket(s); }
#else
using Sock = int;
const Sock kNoSock = -1;
void closeSock(Sock s) { close(s); }
#endif

// connects within timeoutMs (each address in turn), then leaves the socket blocking with I/O timeouts
Sock connectTo(const std::string& host, const std::string& port, int timeoutMs, int ioTimeoutMs, std::string& err) {
    addrinfo hints = {}, *list = nullptr;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host.c_str(), port.c_str(), &hints, &list) != 0 || !list) {
        err = "cannot find " + host;
        return kNoSock;
    }
    Sock s = kNoSock;
    for (addrinfo* ai = list; ai && s == kNoSock; ai = ai->ai_next) {
        s = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (s == kNoSock) continue;
        bool ok = false;
#ifdef _WIN32
        u_long nb = 1;
        ioctlsocket(s, FIONBIO, &nb);
        if (connect(s, ai->ai_addr, int(ai->ai_addrlen)) == 0) {
            ok = true;
        } else if (WSAGetLastError() == WSAEWOULDBLOCK) {
            fd_set w, e;
            FD_ZERO(&w);
            FD_ZERO(&e);
            FD_SET(s, &w);
            FD_SET(s, &e);
            timeval tv{timeoutMs / 1000, (timeoutMs % 1000) * 1000};
            if (select(0, nullptr, &w, &e, &tv) == 1 && FD_ISSET(s, &w)) ok = true;
        }
        nb = 0;
        ioctlsocket(s, FIONBIO, &nb);
        const DWORD io = DWORD(ioTimeoutMs);
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&io), sizeof io);
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&io), sizeof io);
#else
        const int flags = fcntl(s, F_GETFL, 0);
        fcntl(s, F_SETFL, flags | O_NONBLOCK);
        if (connect(s, ai->ai_addr, ai->ai_addrlen) == 0) {
            ok = true;
        } else if (errno == EINPROGRESS) {
            pollfd pf{s, POLLOUT, 0};
            int soErr = 0;
            socklen_t len = sizeof soErr;
            if (poll(&pf, 1, timeoutMs) == 1 && getsockopt(s, SOL_SOCKET, SO_ERROR, &soErr, &len) == 0 && soErr == 0)
                ok = true;
        }
        fcntl(s, F_SETFL, flags);
        timeval tv{ioTimeoutMs / 1000, (ioTimeoutMs % 1000) * 1000};
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
#ifdef SO_NOSIGPIPE
        const int one = 1;
        setsockopt(s, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof one);
#endif
#endif
        if (!ok) {
            closeSock(s);
            s = kNoSock;
        }
    }
    freeaddrinfo(list);
    if (s == kNoSock) err = "no connection to " + host + ":" + port;
    return s;
}

bool sendAll(Sock s, const char* p, size_t n) {
#ifdef MSG_NOSIGNAL
    const int flags = MSG_NOSIGNAL;
#else
    const int flags = 0;
#endif
    while (n) {
        const int sent = int(send(s, p, int(std::min<size_t>(n, 1 << 20)), flags));
        if (sent <= 0) return false;
        p += sent;
        n -= size_t(sent);
    }
    return true;
}
}  // namespace

HttpResponse plainHttp(const HttpRequest& r) {
    HttpResponse out;
#ifdef _WIN32
    static const bool wsaReady = [] {
        WSADATA wsa;
        return WSAStartup(MAKEWORD(2, 2), &wsa) == 0;
    }();
    if (!wsaReady) return out;
#endif
    if (r.url.rfind("http://", 0) != 0) return out;  // (https needs the port's own HTTP function)
    const std::string rest = r.url.substr(7);
    const size_t slash = rest.find('/');
    const std::string hostPort = rest.substr(0, slash), path = slash == std::string::npos ? "/" : rest.substr(slash);
    std::string host = hostPort, port = "80";
    if (!hostPort.empty() && hostPort[0] == '[') {  // [IPv6]:port
        const size_t close = hostPort.find(']');
        host = hostPort.substr(1, close == std::string::npos ? std::string::npos : close - 1);
        if (close != std::string::npos && close + 1 < hostPort.size() && hostPort[close + 1] == ':')
            port = hostPort.substr(close + 2);
    } else if (const size_t colon = hostPort.rfind(':'); colon != std::string::npos) {
        host = hostPort.substr(0, colon);
        port = hostPort.substr(colon + 1);
    }
    std::string err;
    const Sock s = connectTo(host, port, 3000, 30000, err);
    if (s == kNoSock) return out;
    std::string req = std::string(r.body.empty() ? "GET " : "POST ") + path + " HTTP/1.1\r\nHost: " + hostPort +
                      "\r\nConnection: close\r\nUser-Agent: recomp-saves\r\nAccept-Encoding: identity\r\n";
    if (!r.body.empty())
        req += "Content-Type: application/zip\r\nContent-Length: " + std::to_string(r.body.size()) + "\r\n";
    for (const std::string& h : r.headers) req += h + "\r\n";
    req += "\r\n";
    if (!sendAll(s, req.data(), req.size()) || !sendAll(s, r.body.data(), r.body.size())) {
        closeSock(s);
        return out;
    }
    std::string resp;
    size_t headEnd = std::string::npos, want = std::string::npos;
    char buf[65536];
    for (;;) {
        const int n = int(recv(s, buf, sizeof buf, 0));
        if (n <= 0) break;
        resp.append(buf, size_t(n));
        if (headEnd == std::string::npos && (headEnd = resp.find("\r\n\r\n")) != std::string::npos) {
            std::string lower = resp.substr(0, headEnd);
            std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) { return char(tolower(c)); });
            const size_t cl = lower.find("\r\ncontent-length:");
            if (cl != std::string::npos) want = headEnd + 4 + size_t(strtoull(lower.c_str() + cl + 17, nullptr, 10));
        }
        if (want != std::string::npos && resp.size() >= want) break;
    }
    closeSock(s);
    if (resp.rfind("HTTP/1.", 0) != 0 || headEnd == std::string::npos) return out;
    if (want != std::string::npos && resp.size() < want) return out;  // (cut off: no answer)
    out.ok = true;
    out.status = atoi(resp.c_str() + 9);
    out.body = resp.substr(headEnd + 4, want == std::string::npos ? std::string::npos : want - headEnd - 4);
    return out;
}

}  // namespace recomp_saves
