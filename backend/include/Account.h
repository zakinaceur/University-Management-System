#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include "json.hpp"

// One staff account. UNIDORMS is used by dormitory staff only, so every account
// has the same rights: there is no role or permission field.
class Account
{
public:
    Account();
    Account(long long id, std::string fullName, std::string email,
            std::string salt, std::string passwordHash, std::string createdAt);

    long long getId() const;
    std::string getFullName() const;
    std::string getEmail() const;
    std::string getSalt() const;
    std::string getPasswordHash() const;
    std::string getCreatedAt() const;
    std::string getLastLogin() const;
    std::string getInitials() const;
    std::string getRole() const;

    void setFullName(const std::string &fullName);
    void setId(long long id);
    void setEmail(const std::string &email);
    void setSalt(const std::string &salt);
    void setPasswordHash(const std::string &passwordHash);
    void setCreatedAt(const std::string &createdAt);
    void setLastLogin(const std::string &lastLogin);
    void markLogin();

    bool verifyPassword(const std::string &password) const;

    // Sign-up rules. The *Problem helpers return an empty string when the value
    // is valid, or a short message ready to show in the interface.
    static bool isValidFullName(const std::string &fullName);
    static std::string fullNameProblem(const std::string &fullName);
    static bool isValidEmail(const std::string &email);
    static std::string emailProblem(const std::string &email);
    static bool isValidPassword(const std::string &password);
    static std::vector<std::string> passwordProblems(const std::string &password);
    static std::string normalizeEmail(const std::string &email);

    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json &data);

private:
    long long m_id;
    std::string m_fullName;
    std::string m_email;
    std::string m_salt;
    std::string m_passwordHash;
    std::string m_createdAt;
    std::string m_lastLogin;
};

#endif // ACCOUNT_H
