#include "AccountManager.h"
#include "Hash.h"
#include "timeutil.h"
#include <algorithm>
#include <set>

std::string AccountManager::s_lastError = "";

namespace
{
const char *kDefaultAdminFullName = "Dormitory Administrator";
const char *kDefaultAdminEmail = "admin@ensia.edu.dz";
const char *kDefaultAdminPassword = "admin123";
}

AccountManager::AccountManager()
    : m_nextId(1)
{
}

std::string AccountManager::defaultAdminEmail()
{
    return kDefaultAdminEmail;
}

std::string AccountManager::defaultAdminPassword()
{
    return kDefaultAdminPassword;
}

const std::string &AccountManager::lastError()
{
    return s_lastError;
}

long long AccountManager::nextId() const
{
    long long candidate = m_nextId;
    for (const auto &account : m_accounts) {
        if (account.getId() >= candidate) {
            candidate = account.getId() + 1;
        }
    }
    return candidate;
}

long long AccountManager::addAccount(const std::string &fullName, const std::string &email,
                                     const std::string &password)
{
    s_lastError.clear();

    const std::string nameProblem = Account::fullNameProblem(fullName);
    if (!nameProblem.empty()) {
        s_lastError = nameProblem;
        return -1;
    }

    const std::string emailProblem = Account::emailProblem(email);
    if (!emailProblem.empty()) {
        s_lastError = emailProblem;
        return -1;
    }

    const std::string normalizedEmail = Account::normalizeEmail(email);
    if (emailExists(normalizedEmail)) {
        s_lastError = "An account with this email already exists.";
        return -1;
    }

    const std::vector<std::string> passwordProblems = Account::passwordProblems(password);
    if (!passwordProblems.empty()) {
        s_lastError = passwordProblems.front();
        return -1;
    }

    const long long id = nextId();
    const std::string salt = hashing::randomHex(16);
    const std::string passwordHash = hashing::hashPassword(password, salt);

    m_accounts.emplace_back(id, fullName, normalizedEmail, salt, passwordHash,
                            Time::now().toFullString());
    m_nextId = id + 1;
    return id;
}

bool AccountManager::removeAccount(long long id)
{
    s_lastError.clear();

    const auto it = std::find_if(m_accounts.begin(), m_accounts.end(),
                                 [id](const Account &account) {
                                     return account.getId() == id;
                                 });
    if (it == m_accounts.end()) {
        s_lastError = "Account not found.";
        return false;
    }
    m_accounts.erase(it);
    return true;
}

bool AccountManager::changePassword(long long id, const std::string &currentPassword,
                                    const std::string &newPassword)
{
    s_lastError.clear();

    Account *account = findAccount(id);
    if (!account) {
        s_lastError = "Account not found.";
        return false;
    }

    if (!account->verifyPassword(currentPassword)) {
        s_lastError = "Current password is incorrect.";
        return false;
    }

    const std::vector<std::string> passwordProblems = Account::passwordProblems(newPassword);
    if (!passwordProblems.empty()) {
        s_lastError = passwordProblems.front();
        return false;
    }

    if (currentPassword == newPassword) {
        s_lastError = "The new password must be different from the current one.";
        return false;
    }

    const std::string salt = hashing::randomHex(16);
    account->setSalt(salt);
    account->setPasswordHash(hashing::hashPassword(newPassword, salt));
    return true;
}

Account *AccountManager::findAccount(long long id)
{
    for (auto &account : m_accounts) {
        if (account.getId() == id) {
            return &account;
        }
    }
    return nullptr;
}

const Account *AccountManager::findAccount(long long id) const
{
    for (const auto &account : m_accounts) {
        if (account.getId() == id) {
            return &account;
        }
    }
    return nullptr;
}

Account *AccountManager::findAccountByEmail(const std::string &email)
{
    const std::string normalizedEmail = Account::normalizeEmail(email);
    for (auto &account : m_accounts) {
        if (account.getEmail() == normalizedEmail) {
            return &account;
        }
    }
    return nullptr;
}

const Account *AccountManager::findAccountByEmail(const std::string &email) const
{
    const std::string normalizedEmail = Account::normalizeEmail(email);
    for (const auto &account : m_accounts) {
        if (account.getEmail() == normalizedEmail) {
            return &account;
        }
    }
    return nullptr;
}

bool AccountManager::emailExists(const std::string &email) const
{
    return findAccountByEmail(email) != nullptr;
}

Account *AccountManager::authenticate(const std::string &email, const std::string &password)
{
    s_lastError.clear();

    Account *account = findAccountByEmail(email);
    if (!account || !account->verifyPassword(password)) {
        s_lastError = "Incorrect email or password. Please try again.";
        return nullptr;
    }

    account->markLogin();
    return account;
}

bool AccountManager::ensureDefaultAdmin()
{
    s_lastError.clear();

    if (!m_accounts.empty()) {
        return false;
    }

    // The demo password is the one printed on the login screen. It is seeded
    // directly because it is weaker than the rules for new accounts.
    const long long id = nextId();
    const std::string salt = hashing::randomHex(16);
    m_accounts.emplace_back(id, kDefaultAdminFullName, kDefaultAdminEmail, salt,
                            hashing::hashPassword(kDefaultAdminPassword, salt),
                            Time::now().toFullString());
    m_nextId = id + 1;
    return true;
}

const std::vector<Account> &AccountManager::getAccounts() const { return m_accounts; }

int AccountManager::getAccountCount() const
{
    return static_cast<int>(m_accounts.size());
}

nlohmann::json AccountManager::toJson() const
{
    nlohmann::json accounts = nlohmann::json::array();
    for (const auto &account : m_accounts) {
        accounts.push_back(account.toJson());
    }
    return accounts;
}

void AccountManager::fromJson(const nlohmann::json &data)
{
    s_lastError.clear();
    m_accounts.clear();
    m_nextId = 1;

    if (!data.is_array()) {
        return;
    }

    std::set<std::string> seenEmails;
    long long nextId = 1;

    for (const auto &accountData : data) {
        if (!accountData.is_object()) {
            continue;
        }

        Account account;
        account.fromJson(accountData);

        if (account.getEmail().empty() || account.getSalt().empty()
            || account.getPasswordHash().empty()) {
            continue;
        }

        if (!seenEmails.insert(account.getEmail()).second) {
            continue;
        }

        if (account.getId() <= 0) {
            account.setId(nextId++);
        } else {
            nextId = std::max(nextId, account.getId() + 1);
        }

        m_accounts.push_back(account);
    }

    // Duplicate ids can only come from a hand-edited file: give them a new id.
    std::set<long long> usedIds;
    for (std::size_t i = 0; i < m_accounts.size(); ++i) {
        Account &account = m_accounts[i];
        if (usedIds.count(account.getId()) != 0) {
            account.setId(nextId++);
        }
        usedIds.insert(account.getId());
    }

    m_nextId = nextId;
}
