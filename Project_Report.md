# MINI WHATSAPP – CONNECTU
## Project Report

**Project Type:** Console-based application in C  
**Course:** Programming Fundamentals / C Programming  
**Submitted by:** Zoya Naeem and Group Members  
**Department:** Artificial Intelligence  
**University:** University of Kotli, Azad Kashmir  
**Session:** __________  
**Submitted to:** __________

---

## 1. Introduction

Mini WhatsApp – ConnectU is a console-based messaging application developed in the C programming language. It is inspired by the basic layout and features of WhatsApp. The project demonstrates how a messaging application can manage users, messages, groups, status updates, call records and basic privacy options.

The application uses a menu-driven interface. It stores important information in local files so that records can remain available after the program closes.

## 2. Objectives

- Practise structures and functions in C.
- Understand registration and login workflows.
- Store and retrieve data using file handling.
- Implement a simple one-to-one messaging workflow.
- Demonstrate group, status and call simulations.
- Understand basic privacy and administrator concepts.
- Divide development and testing tasks among three group members.

## 3. Tools and Technologies

- Programming language: C
- Compiler: GCC / MinGW
- Editor: Code::Blocks, VS Code, Dev-C++ or any C editor
- Storage: Local binary and text files
- Interface: Terminal / Command Prompt

## 4. System Design

The program uses structures to represent the main entities:

- `User`: phone number, name, password, PIN and account status.
- `Message`: sender, receiver, text, timestamp and delivery flags.
- `Contact`: contact details and unread-message information.
- `Group`: group name, creator, description and members.
- `Status`: status owner, text and timestamp.
- `Call`: call participants, type, direction and duration.
- `AI_Bot`: assistant name.
- `Admin`: administrator credentials.

C does not provide classes or built-in object-oriented programming. Structures and related functions are used to organise data in an OOP-style design.

## 5. Main Features

### 5.1 Registration and Login
A user registers with a phone number, display name, password and six-digit PIN. Login checks the saved credentials and PIN. Password input is masked where the terminal supports it.

### 5.2 Chat System
Users can select another registered user, view conversation messages, send text messages and search messages by keyword. Message records are saved in a local binary file.

### 5.3 Group System
A user can create a group, add registered members, view groups and send a group message. Group messages are stored as message records for the other members.

### 5.4 Status
A user can add a text status and view saved status records. Privacy choices are demonstrated through menu options.

### 5.5 Calls
Voice and video calls are simulated. The program records the selected contact, call type and a sample duration. No real call is placed.

### 5.6 ConnectU AI
ConnectU AI demonstrates a simple rule-based assistant menu with sample smart replies, summary text, grammar-helper input and a status-caption idea. It is not connected to an external AI model.

### 5.7 Admin Dashboard
The administrator signs in using the demonstration credentials `admin` and `admin123`. The dashboard provides user statistics, user listing, account blocking, account deletion, report viewing, broadcast records and system logs.

### 5.8 Settings and Backup
Settings demonstrate privacy choices, PIN-based app-lock simulation, blocking, disappearing-message options and exporting the current user's messages to a text file.

## 6. File Handling

The program uses the following local files:

| File | Purpose |
|---|---|
| `users.dat` | User account records |
| `messages.dat` | Message records |
| `groups.dat` | Group records |
| `statuses.txt` | Text status records |
| `calls.txt` | Simulated call history |
| `reports.txt` | User reports |
| `system.log` | Basic system events |

These files are created automatically when the program saves data. Keep them in the same folder as the executable.

## 7. Program Flow

1. Start the application.
2. Display the welcome screen.
3. Choose registration, login or exit.
4. For a normal user, verify phone, password and PIN.
5. Display the main menu.
6. Open chats, status, calls, AI, groups or settings.
7. Save changes to files.
8. Log out or exit.

## 8. Testing

Test the application using the following cases:

| Test | Expected result |
|---|---|
| Register a new phone number | Account is saved |
| Register the same number again | Duplicate registration is rejected |
| Enter invalid phone format | Error message is shown |
| Enter wrong password | Login is rejected |
| Enter wrong PIN | Verification is rejected |
| Send a message to a registered user | Message is saved |
| Search for an existing keyword | Matching message is displayed |
| Create a group | Group record is saved |
| Login as admin | Admin dashboard opens |
| Login as a blocked user | Access is denied |
| Export chat backup | A text file is created |

## 9. Limitations and Security Notes

This is an educational offline prototype, not a production messaging service.

- Passwords and PINs are stored as plain text in the demonstration data file. A real application must use a secure password-hashing algorithm and protect stored secrets.
- The end-to-end encryption notice is a simulation; messages are not cryptographically encrypted.
- Fingerprint authentication is simulated with a PIN.
- Delivery ticks are demonstration flags, not real network delivery receipts.
- Calls do not connect to microphones or cameras.
- The AI assistant uses sample responses and is not a live AI service.
- Several WhatsApp features, such as real-time presence, reactions, message editing, forwarding, disappearing-message deletion and cloud backup, are proposed extensions rather than fully implemented features.
- The prototype is designed for local classroom demonstration and should not be used to store real personal information.

## 10. Future Scope

1. Add a real-time client-server architecture.
2. Implement genuine end-to-end encryption using established cryptographic libraries and protocols.
3. Add real voice and video calling.
4. Develop a Flutter mobile application.
5. Connect a secure database and authenticated backend.
6. Integrate a real AI service for chat summaries, translation and grammar correction.
7. Add profile pictures, media uploads, reactions and message editing.
8. Improve security with password hashing, access control and encrypted storage.

## 11. Conclusion

Mini WhatsApp – ConnectU demonstrates important C programming concepts through a messaging-app-inspired project. It combines structures, functions, conditional statements, loops, input validation and file handling in one application. The project provides a useful foundation for understanding how larger communication applications are organised.

---

# How to Compile and Run

## Windows (GCC / MinGW)

1. Install GCC through MinGW-w64 or MSYS2.
2. Save the source file as `connectu.c`.
3. Open Command Prompt in the project folder.
4. Compile:

```bash
gcc -std=c11 -Wall -Wextra -o connectu.exe connectu.c
```

5. Run:

```bash
connectu.exe
```

## Linux / macOS

```bash
gcc -std=c11 -Wall -Wextra -o connectu connectu.c
./connectu
```

If the compiler reports warnings, review them before submission. Run the program from its project folder so that its data files are stored together.

## Demo Accounts

- Register two normal user accounts yourself to test messaging.
- Admin ID: `admin`
- Admin password: `admin123`

Do not use real passwords or private phone numbers in the classroom demonstration.

---

# 15 Viva Questions with Answers

**Q1. What is the name of your project?**  
Mini WhatsApp – ConnectU.

**Q2. Which programming language is used?**  
The project is developed in C.

**Q3. What is a structure in C?**  
A structure is a user-defined data type that groups different variables under one name.

**Q4. Why did you use structures?**  
To organise related information about users, messages, groups and calls.

**Q5. Is C an object-oriented language?**  
No. C is procedural. We use structures and functions to organise the program in an OOP-style manner.

**Q6. What is file handling?**  
File handling allows a program to store data in files and read it later.

**Q7. Why is file handling used in this project?**  
It helps preserve user, message and group records after the program closes.

**Q8. What is the purpose of `fopen()`?**  
It opens a file in a specified mode.

**Q9. What is the purpose of `fwrite()`?**  
It writes binary data to a file.

**Q10. What is the purpose of `fread()`?**  
It reads binary data from a file.

**Q11. What is a function?**  
A function is a reusable block of code that performs a specific task.

**Q12. What is input validation?**  
Input validation checks whether entered data is acceptable before processing it.

**Q13. How does the login system work?**  
It checks the entered phone number, password and PIN against the saved user record.

**Q14. What is the difference between text and binary files?**  
Text files store readable characters, while binary files store data in binary form.

**Q15. What improvements can be made in the future?**  
Real encryption, a secure backend, real-time messaging, video calls, Flutter mobile support and live AI integration.

---

# Suggested Work Distribution for Three Members

| Member | Responsibilities |
|---|---|
| Member 1 | Welcome screen, registration, login, structures and file handling |
| Member 2 | Chats, messages, contacts and group system |
| Member 3 | Status, calls, AI simulation, settings, admin dashboard, testing and report |

All members should understand the complete program and be prepared to explain their own modules.
