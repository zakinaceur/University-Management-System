#ifndef HASH_H
#define HASH_H

#include <cstddef>
#include <string>

namespace hashing
{
// Lower-case hexadecimal SHA-256 digest of the given bytes.
std::string sha256(const std::string &input);

// Cryptographically random bytes, returned as a hexadecimal string.
std::string randomHex(std::size_t byteCount);

// Salted, iterated SHA-256. Used to store account passwords without keeping
// them in plain text. Not a replacement for a dedicated password library, but
// good enough for a local desktop project.
std::string hashPassword(const std::string &password, const std::string &salt);
}

#endif // HASH_H
