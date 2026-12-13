#ifndef ACCOUNTMANAGER_H
#define ACCOUNTMANAGER_H

#include <string>
#include <vector>
#include "Account.h"
#include "json.hpp"

// Owns every staff account: sign-up, sign-in, password changes and JSON
// persistence. A default administrator is created on first run so the
// application can be opened without any manual setup.
class AccountManager
{
public:
    AccountManager();

    static std::string defaultAdminEmail();
    static std::string defaultAdminPassword();

    // Creates an account after checking the sign-up rules. Returns the new ID,
    // or -1 on invalid data. The reason is available from lastError().
    long long addAccount(const std::string &fullName, const std::string &email,
                         const std::string &password);
    bool removeAccount(long long id);
    bool changePassword(long long id, const std::string &currentPassword,
                        const std::string &newPassword);

    Account *findAccount(long long id);
    const Account *findAccount(long long id) const;
    Account *findAccountByEmail(const std::string &email);
    const Account *findAccountByEmail(const std::string &email) const;
    bool emailExists(const std::string &email) const;

    // Checks the credentials and records the login time. Returns the account,
    // or nullptr when the email/password pair is wrong.
    Account *authenticate(const std::string &email, const std::string &password);

    // Creates the default administrator when there is no account yet.
    bool ensureDefaultAdmin();

    const std::vector<Account> &getAccounts() const;
    int getAccountCount() const;

    static const std::string &lastError();

    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json &data);

private:
    long long nextId() const;

    std::vector<Account> m_accounts;
    long long m_nextId;
    static std::string s_lastError;
};

#endif // ACCOUNTMANAGER_H
