#include "Account.h"
#include "Hash.h"
#include "timeutil.h"
#include <algorithm>
#include <cctype>

namespace
{
std::string trim(const std::string &value)
{
    std::size_t start = 0;
    while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }
    std::size_t end = value.size();
    while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }
    return value.substr(start, end - start);
}

std::string toLower(std::string value)
{
    for (char &character : value) {
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    }
    return value;
}

bool isLetterOrSpace(char character)
{
    const unsigned char byte = static_cast<unsigned char>(character);
    return std::isalpha(byte) || byte >= 128 || character == ' ';
}

bool isAllowedNameCharacter(char character)
{
    return isLetterOrSpace(character) || character == '\'' || character == '-'
        || character == '.';
}

bool constantTimeEquals(const std::string &left, const std::string &right)
{
    if (left.size() != right.size()) {
        return false;
    }
    unsigned char difference = 0;
    for (std::size_t i = 0; i < left.size(); ++i) {
        difference |= static_cast<unsigned char>(left[i] ^ right[i]);
    }
    return difference == 0;
}
}

Account::Account()
    : m_id(0)
{
}

Account::Account(long long id, std::string fullName, std::string email,
                 std::string salt, std::string passwordHash, std::string createdAt)
    : m_id(id),
      m_fullName(std::move(fullName)),
      m_email(normalizeEmail(email)),
      m_salt(std::move(salt)),
      m_passwordHash(std::move(passwordHash)),
      m_createdAt(std::move(createdAt))
{
}

long long Account::getId() const { return m_id; }
std::string Account::getFullName() const { return m_fullName; }
std::string Account::getEmail() const { return m_email; }
std::string Account::getSalt() const { return m_salt; }
std::string Account::getPasswordHash() const { return m_passwordHash; }
std::string Account::getCreatedAt() const { return m_createdAt; }
std::string Account::getLastLogin() const { return m_lastLogin; }

std::string Account::getRole() const
{
    return "Administrator";
}

std::string Account::getInitials() const
{
    std::string initials;
    bool startOfWord = true;

    for (const char character : m_fullName) {
        if (std::isspace(static_cast<unsigned char>(character))) {
            startOfWord = true;
            continue;
        }
        if (startOfWord && initials.size() < 2) {
            initials.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(character))));
        }
        startOfWord = false;
    }

    if (initials.empty()) {
        return "?";
    }
    return initials;
}

void Account::setFullName(const std::string &fullName) { m_fullName = trim(fullName); }
void Account::setId(long long id) { m_id = id; }
void Account::setEmail(const std::string &email) { m_email = normalizeEmail(email); }
void Account::setSalt(const std::string &salt) { m_salt = salt; }
void Account::setPasswordHash(const std::string &passwordHash) { m_passwordHash = passwordHash; }
void Account::setCreatedAt(const std::string &createdAt) { m_createdAt = createdAt; }
void Account::setLastLogin(const std::string &lastLogin) { m_lastLogin = lastLogin; }

void Account::markLogin()
{
    m_lastLogin = Time::now().toFullString();
}

bool Account::verifyPassword(const std::string &password) const
{
    if (m_salt.empty() || m_passwordHash.empty() || password.empty()) {
        return false;
    }
    return constantTimeEquals(hashing::hashPassword(password, m_salt), m_passwordHash);
}

std::string Account::normalizeEmail(const std::string &email)
{
    return toLower(trim(email));
}

bool Account::isValidFullName(const std::string &fullName)
{
    return fullNameProblem(fullName).empty();
}

std::string Account::fullNameProblem(const std::string &fullName)
{
    const std::string value = trim(fullName);

    if (value.empty()) {
        return "Full name is required.";
    }
    if (value.size() < 3) {
        return "Full name is too short.";
    }
    if (value.size() > 80) {
        return "Full name is too long (80 characters maximum).";
    }

    int letters = 0;
    for (const char character : value) {
        if (!isAllowedNameCharacter(character)) {
            return "Full name can only contain letters, spaces, ' - and .";
        }
        if (isLetterOrSpace(character) && character != ' ') {
            ++letters;
        }
    }

    if (letters < 2) {
        return "Full name must contain at least two letters.";
    }
    return "";
}

bool Account::isValidEmail(const std::string &email)
{
    return emailProblem(email).empty();
}

std::string Account::emailProblem(const std::string &email)
{
    const std::string value = trim(email);

    if (value.empty()) {
        return "Email is required.";
    }
    if (value.size() > 254) {
        return "Email is too long (254 characters maximum).";
    }

    const std::size_t at = value.find('@');
    if (at == std::string::npos) {
        return "Email must contain '@'.";
    }
    if (at != value.rfind('@')) {
        return "Email must contain a single '@'.";
    }
    if (at == 0 || at + 1 >= value.size()) {
        return "Email must have a name and a domain, like name@ensia.edu.dz";
    }

    const std::string local = value.substr(0, at);
    const std::string domain = value.substr(at + 1);

    if (local.size() > 64) {
        return "The part before '@' is too long (64 characters maximum).";
    }
    if (local.front() == '.' || local.back() == '.' || local.find("..") != std::string::npos) {
        return "Email cannot start or end with a dot, or contain two dots in a row.";
    }

    for (const char character : local) {
        const unsigned char byte = static_cast<unsigned char>(character);
        const bool allowed = std::isalnum(byte) || character == '.' || character == '_'
            || character == '%' || character == '+' || character == '-';
        if (!allowed) {
            return "Email contains an invalid character.";
        }
    }

    if (domain.front() == '.' || domain.back() == '.' || domain.find("..") != std::string::npos) {
        return "Email domain cannot start or end with a dot, or contain two dots in a row.";
    }

    const std::size_t lastDot = domain.rfind('.');
    if (lastDot == std::string::npos || lastDot == 0 || lastDot + 1 >= domain.size()) {
        return "Email domain must contain a dot, like ensia.edu.dz";
    }

    const std::string extension = domain.substr(lastDot + 1);
    if (extension.size() < 2 || extension.size() > 24) {
        return "The end of the email domain is invalid.";
    }
    for (const char character : extension) {
        if (!std::isalpha(static_cast<unsigned char>(character))) {
            return "The end of the email domain must be letters only.";
        }
    }

    for (const char character : domain) {
        const unsigned char byte = static_cast<unsigned char>(character);
        if (!(std::isalnum(byte) || character == '.' || character == '-')) {
            return "Email domain contains an invalid character.";
        }
    }

    std::size_t labelStart = 0;
    while (labelStart < domain.size()) {
        const std::size_t labelEnd = domain.find('.', labelStart);
        const std::string label = domain.substr(
            labelStart, labelEnd == std::string::npos ? std::string::npos : labelEnd - labelStart);
        if (label.empty() || label.front() == '-' || label.back() == '-') {
            return "Each part of the email domain must be a valid word.";
        }
        if (labelEnd == std::string::npos) {
            break;
        }
        labelStart = labelEnd + 1;
    }

    return "";
}

bool Account::isValidPassword(const std::string &password)
{
    return passwordProblems(password).empty();
}

std::vector<std::string> Account::passwordProblems(const std::string &password)
{
    std::vector<std::string> problems;

    if (password.empty()) {
        problems.push_back("Password is required.");
        return problems;
    }
    if (password.size() < 8) {
        problems.push_back("Use at least 8 characters.");
    }
    if (password.size() > 128) {
        problems.push_back("Use at most 128 characters.");
    }

    bool hasUpper = false;
    bool hasLower = false;
    bool hasDigit = false;

    for (const char character : password) {
        const unsigned char byte = static_cast<unsigned char>(character);
        if (std::isupper(byte)) {
            hasUpper = true;
        } else if (std::islower(byte)) {
            hasLower = true;
        } else if (std::isdigit(byte)) {
            hasDigit = true;
        }
    }

    if (!hasUpper) {
        problems.push_back("Add at least one uppercase letter.");
    }
    if (!hasLower) {
        problems.push_back("Add at least one lowercase letter.");
    }
    if (!hasDigit) {
        problems.push_back("Add at least one digit.");
    }

    return problems;
}

nlohmann::json Account::toJson() const
{
    nlohmann::json data;
    data["id"] = m_id;
    data["fullName"] = m_fullName;
    data["email"] = m_email;
    data["salt"] = m_salt;
    data["passwordHash"] = m_passwordHash;
    data["createdAt"] = m_createdAt;
    data["lastLogin"] = m_lastLogin;
    return data;
}

void Account::fromJson(const nlohmann::json &data)
{
    m_id = data.value("id", 0LL);
    m_fullName = data.value("fullName", "");
    m_email = normalizeEmail(data.value("email", ""));
    m_salt = data.value("salt", "");
    m_passwordHash = data.value("passwordHash", "");
    m_createdAt = data.value("createdAt", "");
    m_lastLogin = data.value("lastLogin", "");
}
