// PASSWORD ENCRYPTER AND MANAGER

#include <iostream>

#include <string>
// to use strings

#include <fstream>
// to read and write files

#include <vector>
// to use vectors

using namespace std;

// ---STRUCTS---

struct Password
{
    string website;
    string username;
    string password;
};

// ---ENCRYPT PASSWORD---

string encrypt(string password)
{
    for (int i = 0; i < password.size(); i = i + 1)
    {
        if (password[i] >= 32 && password[i] <= 126)
        {
            password[i] = 158 - password[i];
        }
    }

    return password;
}

// ---DECRYPT PASSWORD---

string decrypt(string password)
{
    return encrypt(password);
}

// ---LOGIN---

bool login()
{
    string master;
    string confirm;
    string saved;

    ifstream file("master.txt");

    if (!file)
    {
        ifstream existing("passwords.txt");

        if (existing)
        {
            cout << "Master password file is missing!" << endl;
            return false;
        }

        do
        {
            cout << "Create your master password: ";

            if (!getline(cin, master))
            {
                return false;
            }

            if (master.size() < 8)
            {
                cout << "Minimum 8 characters required!" << endl;
            }
            else
            {
                cout << "Confirm your master password: ";

                if (!getline(cin, confirm))
                {
                    return false;
                }

                if (master != confirm)
                {
                    cout << "Passwords do not match!" << endl;
                }
            }

        } while (master.size() < 8 || master != confirm);

        ofstream newfile("master.txt");

        if (!newfile)
        {
            cout << "Error creating account!" << endl;
            return false;
        }

        newfile << encrypt(master) << endl;

        newfile.close();

        if (!newfile)
        {
            cout << "Error saving account!" << endl;
            return false;
        }

        cout << "Account created successfully!" << endl;

        return true;
    }

    if (!getline(file, saved) || saved == "")
    {
        cout << "Invalid master password file!" << endl;
        return false;
    }

    file.close();

    for (int attempts = 0; attempts < 3; attempts = attempts + 1)
    {
        cout << "Enter your master password: ";

        if (!getline(cin, master))
        {
            return false;
        }

        if (encrypt(master) == saved)
        {
            cout << "Login successful!" << endl;
            return true;
        }

        cout << "Incorrect password!" << endl;
        cout << "Attempts remaining: " << 2 - attempts << endl;
    }

    cout << "Access denied!" << endl;

    return false;
}

// ---SAVE PASSWORDS---

bool savePasswords(vector<Password>& passwords)
{
    ofstream file("passwords.txt");

    if (!file)
    {
        cout << "Error opening file!" << endl;
        return false;
    }

    for (int i = 0; i < passwords.size(); i = i + 1)
    {
        file << passwords[i].website << endl;
        file << passwords[i].username << endl;
        file << passwords[i].password << endl;
    }

    file.close();

    if (!file)
    {
        cout << "Error saving passwords!" << endl;
        return false;
    }

    return true;
}

// ---LOAD PASSWORDS---

bool loadPasswords(vector<Password>& passwords)
{
    ifstream file("passwords.txt");

    Password p;

    if (!file)
    {
        return true;
    }

    while (getline(file, p.website))
    {
        if (!getline(file, p.username) ||
            !getline(file, p.password))
        {
            cout << "Invalid passwords file!" << endl;
            return false;
        }

        if (p.website == "" || p.username == "" || p.password == "")
        {
            cout << "Invalid saved account!" << endl;
            return false;
        }

        passwords.push_back(p);
    }

    if (!file.eof())
    {
        cout << "Error reading passwords!" << endl;
        return false;
    }

    file.close();

    return true;
}

// ---PASSWORD STRENGTH CHECKER---

void checkPassword(string password)
{
    int score = 0;

    bool uppercase = false;
    bool lowercase = false;
    bool number = false;
    bool special = false;

    for (int i = 0; i < password.size(); i = i + 1)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
        {
            uppercase = true;
        }
        else if (password[i] >= 'a' && password[i] <= 'z')
        {
            lowercase = true;
        }
        else if (password[i] >= '0' && password[i] <= '9')
        {
            number = true;
        }
        else if (password[i] != ' ')
        {
            special = true;
        }
    }

    if (password.size() >= 12)
    {
        score = score + 1;
    }

    if (uppercase == true)
    {
        score = score + 1;
    }

    if (lowercase == true)
    {
        score = score + 1;
    }

    if (number == true)
    {
        score = score + 1;
    }

    if (special == true)
    {
        score = score + 1;
    }

    cout << "Password score: " << score << "/5" << endl;

    if (score <= 2 || password.size() < 8)
    {
        cout << "Weak password!" << endl;
    }
    else if (score <= 4)
    {
        cout << "Medium password!" << endl;
    }
    else
    {
        cout << "Strong password!" << endl;
    }
}

// ---MAIN---

int main()
{
    vector<Password> passwords;
    vector<Password> updated;

    Password p;

    string option;
    string search;
    string id;
    string confirm;

    int position;
    bool found;

    cout << "==============================" << endl;
    cout << "       PASSWORD MANAGER" << endl;
    cout << "            V1.0.0" << endl;
    cout << "==============================" << endl;

    if (login() == false)
    {
        return 0;
    }

    if (loadPasswords(passwords) == false)
    {
        return 0;
    }

    do
    {
        cout << "\n============================" << endl;
        cout << "          MAIN MENU" << endl;
        cout << "==============================" << endl;
        cout << "1 - Add password" << endl;
        cout << "2 - View passwords" << endl;
        cout << "3 - Search password" << endl;
        cout << "4 - Edit password" << endl;
        cout << "5 - Delete password" << endl;
        cout << "6 - Check password strength" << endl;
        cout << "0 - Exit" << endl;
        cout << "==============================" << endl;

        cout << "Saved passwords: " << passwords.size() << endl;

        cout << "\nOption: ";

        if (!getline(cin, option))
        {
            break;
        }

        // ---ADD PASSWORD---

        if (option == "1")
        {
            cout << "Website: ";

            if (!getline(cin, p.website))
            {
                return 0;
            }

            cout << "Username: ";

            if (!getline(cin, p.username))
            {
                return 0;
            }

            cout << "Password: ";

            if (!getline(cin, p.password))
            {
                return 0;
            }

            if (p.website == "" ||
                p.username == "" ||
                p.password == "")
            {
                cout << "All fields are required!" << endl;
            }
            else
            {
                found = false;

                for (int i = 0; i < passwords.size(); i = i + 1)
                {
                    if (passwords[i].website == p.website &&
                        passwords[i].username == p.username)
                    {
                        found = true;
                    }
                }

                if (found == true)
                {
                    cout << "Account already exists!" << endl;
                }
                else
                {
                    p.password = encrypt(p.password);

                    updated = passwords;
                    updated.push_back(p);

                    if (savePasswords(updated))
                    {
                        passwords = updated;
                        cout << "Password saved!" << endl;
                    }
                }
            }
        }

        // ---VIEW PASSWORDS---

        else if (option == "2")
        {
            if (passwords.empty())
            {
                cout << "No passwords saved!" << endl;
            }
            else
            {
                for (int i = 0; i < passwords.size(); i = i + 1)
                {
                    cout << "\n------------------------------" << endl;
                    cout << "ID: " << i + 1 << endl;
                    cout << "Website: " << passwords[i].website << endl;
                    cout << "Username: " << passwords[i].username << endl;
                    cout << "Password: " << decrypt(passwords[i].password) << endl;
                }
            }
        }

        // ---SEARCH PASSWORD---

        else if (option == "3")
        {
            if (passwords.empty())
            {
                cout << "No passwords saved!" << endl;
            }
            else
            {
                found = false;

                cout << "Search website: ";

                if (!getline(cin, search))
                {
                    return 0;
                }

                if (search == "")
                {
                    cout << "Search cannot be empty!" << endl;
                }
                else
                {
                    for (int i = 0; i < passwords.size(); i = i + 1)
                    {
                        if (passwords[i].website == search)
                        {
                            cout << "\nUsername: " << passwords[i].username << endl;
                            cout << "Password: " << decrypt(passwords[i].password) << endl;

                            found = true;
                        }
                    }

                    if (found == false)
                    {
                        cout << "Password not found!" << endl;
                    }
                }
            }
        }

        // ---EDIT OR DELETE PASSWORD---

        else if (option == "4" || option == "5")
        {
            if (passwords.empty())
            {
                cout << "No passwords saved!" << endl;
            }
            else
            {
                position = -1;

                for (int i = 0; i < passwords.size(); i = i + 1)
                {
                    cout << i + 1 << " - "
                         << passwords[i].website << " - "
                         << passwords[i].username << endl;
                }

                cout << "Password ID: ";

                if (!getline(cin, id))
                {
                    return 0;
                }

                for (int i = 0; i < passwords.size(); i = i + 1)
                {
                    if (id == to_string(i + 1))
                    {
                        position = i;
                    }
                }

                if (position == -1)
                {
                    cout << "Invalid ID!" << endl;
                }

                // EDIT PASSWORD

                else if (option == "4")
                {
                    cout << "New password: ";

                    if (!getline(cin, p.password))
                    {
                        return 0;
                    }

                    if (p.password == "")
                    {
                        cout << "Password cannot be empty!" << endl;
                    }
                    else
                    {
                        updated = passwords;

                        updated[position].password = encrypt(p.password);

                        if (savePasswords(updated))
                        {
                            passwords = updated;
                            cout << "Password updated!" << endl;
                        }
                    }
                }

                // DELETE PASSWORD

                else
                {
                    cout << "Confirm deletion (y/n): ";

                    if (!getline(cin, confirm))
                    {
                        return 0;
                    }

                    if (confirm == "y" || confirm == "Y")
                    {
                        updated = passwords;

                        updated.erase(updated.begin() + position);

                        if (savePasswords(updated))
                        {
                            passwords = updated;
                            cout << "Password deleted!" << endl;
                        }
                    }
                    else if (confirm == "n" || confirm == "N")
                    {
                        cout << "Deletion cancelled!" << endl;
                    }
                    else
                    {
                        cout << "Invalid confirmation!" << endl;
                    }
                }
            }
        }

// ---CHECK PASSWORD STRENGTH---

else if (option == "6")
{
    cout << "Enter password: ";

    if (!getline(cin, p.password))
    {
        return 0;
    }

    if (p.password == "")
    {
        cout << "Password cannot be empty!" << endl;
    }
    else
    {
        checkPassword(p.password);
    }
}

        // ---EXIT---

        else if (option == "0")
        {
            cout << "Session closed!" << endl;
        }

        // ---INVALID OPTION---

        else
        {
            cout << "Invalid option!" << endl;
        }

    } while (option != "0");

    return 0;
}
