<h1 align="center">Password Encrypter & Manager</h1>

<p align="center">
  A lightweight password manager built with C++.
</p>

<div align="center">
  <img src="https://skillicons.dev/icons?i=cpp&theme=dark"/>
</div>

---

## Overview

An educational cybersecurity project focused on password management, authentication, data protection and file handling using C++.

## Features

- [x] Master password creation
- [x] Master password authentication
- [x] Limited login attempts
- [x] Add passwords
- [x] View saved passwords
- [x] Search passwords
- [x] Edit passwords
- [x] Delete passwords
- [x] Duplicate account detection
- [x] Basic password obfuscation
- [x] Persistent local storage
- [x] Input validation
- [x] File error handling

## Technologies

- C++
- Standard C++ Library
- Structures
- Vectors
- File handling

## Installation

Clone the repository:

```bash
git clone https://github.com/joseff-24/password-encrypter-and-manager.git
```

Open the project directory:

```bash
cd password-encrypter-and-manager
```

Compile the program:

```bash
g++ main.cpp -o password-manager
```

Run on Windows:

```bash
.\password-manager.exe
```

Run on Linux:

```bash
./password-manager
```

## Usage

On the first launch, create and confirm your master password. On subsequent launches, enter your master password to access the main menu.

```text
==============================
       PASSWORD MANAGER
            V1.0.0
==============================

1 - Add password
2 - View passwords
3 - Search password
4 - Edit password
5 - Delete password
0 - Exit
==============================
```

## Project Structure

```text
password-encrypter-and-manager/
├── main.cpp
├── README.md
├── LICENSE
└── .gitignore
```

The following files are automatically generated during use:

- `master.txt` — Master password storage.
- `passwords.txt` — Saved account credentials.

Both files are excluded from version control.

## Roadmap

- [ ] Improved password encryption
- [ ] AES-256 encryption
- [ ] Secure master password hashing
- [ ] Hidden password input
- [ ] Password strength checker
- [ ] Automatic session locking
- [ ] Automated tests
- [ ] Graphical user interface

## Security Notice

This project is intended for educational purposes only.

The current implementation uses basic reversible character obfuscation rather than secure cryptographic encryption. It is not suitable for storing real credentials.

## Project Status

**Version:** 1.0.0

Currently in development.

## License

This project is licensed under the [MIT License](LICENSE).

## Author

Developed by [José Miguel](https://github.com/joseff-24).
