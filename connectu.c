/*
 * Mini WhatsApp - ConnectU
 * University C Programming Project
 *
 * NOTE:
 * This is a terminal-based educational simulation. It demonstrates
 * structures, functions, arrays, input validation and file handling.
 * It does NOT implement real WhatsApp networking, real encryption,
 * biometric authentication, or a production AI model.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#define MAX_USERS 100
#define MAX_MESSAGES 1000
#define MAX_GROUPS 100
#define NAME_LEN 50
#define PHONE_LEN 20
#define PASS_LEN 50
#define TEXT_LEN 500
#define FILE_USERS "users.dat"
#define FILE_MESSAGES "messages.dat"
#define FILE_GROUPS "groups.dat"
#define FILE_REPORTS "reports.txt"
#define FILE_LOG "system.log"

typedef struct {
    char phone[PHONE_LEN];
    char name[NAME_LEN];
    char password[PASS_LEN];
    char pin[7];
    int blocked;
    int is_admin;
} User;

typedef struct {
    char sender[PHONE_LEN];
    char receiver[PHONE_LEN];
    char text[TEXT_LEN];
    char timestamp[30];
    int starred;
    int deleted;
    int delivered;
    int seen;
} Message;

typedef struct {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char last_message[TEXT_LEN];
    int unread;
} Contact;

typedef struct {
    char name[NAME_LEN];
    char creator[PHONE_LEN];
    char description[TEXT_LEN];
    char members[10][PHONE_LEN];
    int member_count;
} Group;

typedef struct {
    char owner[PHONE_LEN];
    char text[TEXT_LEN];
    char timestamp[30];
    int type; /* 1=text, 2=photo simulation */
} Status;

typedef struct {
    char owner[PHONE_LEN];
    char other_party[PHONE_LEN];
    char type[12];
    char direction[12];
    int duration_seconds;
    char timestamp[30];
} Call;

typedef struct {
    char name[30];
} AI_Bot;

typedef struct {
    char username[20];
    char password[20];
} Admin;

static User users[MAX_USERS];
static Message messages[MAX_MESSAGES];
static Group groups[MAX_GROUPS];
static int user_count = 0, message_count = 0, group_count = 0;
static char current_phone[PHONE_LEN] = "";

void trim_newline(char *s) {
    size_t n = strlen(s);
    if (n && s[n - 1] == '\n') s[n - 1] = '\0';
}

void read_line(const char *prompt, char *out, size_t size) {
    printf("%s", prompt);
    if (!fgets(out, (int)size, stdin)) {
        out[0] = '\0';
        clearerr(stdin);
        return;
    }
    trim_newline(out);
}

int read_int(const char *prompt, int min, int max) {
    char buf[64], *end;
    long value;
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        value = strtol(buf, &end, 10);
        while (*end && isspace((unsigned char)*end)) end++;
        if (buf[0] && *end == '\0' && value >= min && value <= max)
            return (int)value;
        printf("Invalid choice. Enter a number from %d to %d.\n", min, max);
    }
}

void read_password(const char *prompt, char *out, size_t size) {
    size_t i = 0;
    printf("%s", prompt);
#ifdef _WIN32
    while (i + 1 < size) {
        int ch = _getch();
        if (ch == '\r' || ch == '\n') break;
        if (ch == 8) {
            if (i) { i--; printf("\b \b"); }
        } else if (isprint(ch)) {
            out[i++] = (char)ch;
            printf("*");
        }
    }
#else
    struct termios oldt, newt;
    if (tcgetattr(STDIN_FILENO, &oldt) == 0) {
        newt = oldt;
        newt.c_lflag &= (tcflag_t)~ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        while (i + 1 < size) {
            int ch = getchar();
            if (ch == '\n' || ch == EOF) break;
            if (ch == 127 || ch == 8) {
                if (i) i--;
            } else if (isprint(ch)) out[i++] = (char)ch;
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        printf("\n");
    } else {
        read_line("", out, size);
        return;
    }
#endif
    out[i] = '\0';
    printf("\n");
}

void timestamp_now(char *out, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t) strftime(out, size, "%Y-%m-%d %H:%M", t);
    else snprintf(out, size, "unknown-time");
}

void log_event(const char *event) {
    FILE *f = fopen(FILE_LOG, "a");
    if (f) {
        char ts[30]; timestamp_now(ts, sizeof(ts));
        fprintf(f, "[%s] %s\n", ts, event);
        fclose(f);
    }
}

void save_users(void) {
    FILE *f = fopen(FILE_USERS, "wb");
    if (f) { fwrite(&user_count, sizeof(int), 1, f); fwrite(users, sizeof(User), user_count, f); fclose(f); }
}
void save_messages(void) {
    FILE *f = fopen(FILE_MESSAGES, "wb");
    if (f) { fwrite(&message_count, sizeof(int), 1, f); fwrite(messages, sizeof(Message), message_count, f); fclose(f); }
}
void save_groups(void) {
    FILE *f = fopen(FILE_GROUPS, "wb");
    if (f) { fwrite(&group_count, sizeof(int), 1, f); fwrite(groups, sizeof(Group), group_count, f); fclose(f); }
}

void load_data(void) {
    FILE *f = fopen(FILE_USERS, "rb");
    if (f) { if (fread(&user_count, sizeof(int), 1, f) != 1 || user_count < 0 || user_count > MAX_USERS) user_count = 0;
        if (user_count && fread(users, sizeof(User), user_count, f) != (size_t)user_count) user_count = 0;
        fclose(f); }
    f = fopen(FILE_MESSAGES, "rb");
    if (f) { if (fread(&message_count, sizeof(int), 1, f) != 1 || message_count < 0 || message_count > MAX_MESSAGES) message_count = 0;
        if (message_count && fread(messages, sizeof(Message), message_count, f) != (size_t)message_count) message_count = 0;
        fclose(f); }
    f = fopen(FILE_GROUPS, "rb");
    if (f) { if (fread(&group_count, sizeof(int), 1, f) != 1 || group_count < 0 || group_count > MAX_GROUPS) group_count = 0;
        if (group_count && fread(groups, sizeof(Group), group_count, f) != (size_t)group_count) group_count = 0;
        fclose(f); }
}

int find_user(const char *phone) {
    for (int i = 0; i < user_count; i++)
        if (strcmp(users[i].phone, phone) == 0) return i;
    return -1;
}

int valid_phone(const char *p) {
    int digits = 0;
    for (int i = 0; p[i]; i++) {
        if (isdigit((unsigned char)p[i])) digits++;
        else if (p[i] != '+' && p[i] != '-' && p[i] != ' ') return 0;
    }
    return digits >= 7 && digits <= 15;
}

void header(const char *title) {
    printf("\n\033[42;97m  CONNECTU  \033[0m \033[32m| %s\033[0m\n", title);
    printf("------------------------------------------------------------\n");
}

void welcome(void) {
    printf("\033[32m");
    puts("      _       _       _   _");
    puts("     | |     | |     | \\ | |");
    puts("     | | ___ | |__   |  \\| |");
    puts(" _   | |/ _ \\| '_ \\  | . ` |");
    puts("| |__| | (_) | |_) | | |\\  |");
    puts(" \\____/ \\___/|_.__/  |_| \\_|");
    printf("\033[0m");
    puts("\n              MINI WHATSAPP - ConnectU");
    puts("           Connect • Chat • Share");
    puts("        Group Members: Member 1 | Member 2 | Member 3");
    puts("        (Replace member placeholders before submission)\n");
}

void register_user(void) {
    if (user_count >= MAX_USERS) { puts("User capacity reached."); return; }
    User u = {0};
    read_line("Enter phone number: ", u.phone, sizeof(u.phone));
    if (!valid_phone(u.phone)) { puts("Phone number format is not valid."); return; }
    if (find_user(u.phone) >= 0) { puts("This phone number is already registered."); return; }
    read_line("Enter your name: ", u.name, sizeof(u.name));
    if (!u.name[0]) { puts("Name cannot be empty."); return; }
    read_password("Create password: ", u.password, sizeof(u.password));
    if (strlen(u.password) < 4) { puts("Use at least 4 characters for this classroom demo."); return; }
    char pin[20];
    read_line("Set a 6-digit two-step PIN: ", pin, sizeof(pin));
    if (strlen(pin) != 6 || strspn(pin, "0123456789") != 6) { puts("PIN must contain exactly 6 digits."); return; }
    strcpy(u.pin, pin);
    u.blocked = 0; u.is_admin = 0;
    users[user_count++] = u;
    save_users();
    log_event("New user registered");
    puts("Registration successful. You can now log in.");
}

void admin_dashboard(void) {
    int choice;
    do {
        header("ADMIN DASHBOARD");
        puts("1. View statistics\n2. View all users\n3. Delete user\n4. Block/unblock user");
        puts("5. View reports\n6. Broadcast message\n7. View system log\n0. Logout");
        choice = read_int("Select: ", 0, 7);
        if (choice == 1) {
            printf("Total users: %d\nTotal messages: %d\nTotal groups: %d\n", user_count, message_count, group_count);
            puts("Active users today: Not tracked in this offline prototype.");
        } else if (choice == 2) {
            for (int i=0;i<user_count;i++) printf("%s | %s | %s\n", users[i].name, users[i].phone, users[i].blocked?"BLOCKED":"ACTIVE");
        } else if (choice == 3 || choice == 4) {
            char p[PHONE_LEN]; read_line("Enter target phone: ", p, sizeof(p));
            int idx = find_user(p);
            if (idx < 0) puts("User not found.");
            else if (choice == 3) {
                for (int j=idx;j<user_count-1;j++) users[j]=users[j+1];
                user_count--; save_users(); puts("User deleted.");
            } else {
                users[idx].blocked = !users[idx].blocked; save_users();
                puts(users[idx].blocked?"User blocked.":"User unblocked.");
            }
        } else if (choice == 5) {
            FILE *f=fopen(FILE_REPORTS,"r"); char line[300];
            if (!f) puts("No reports yet.");
            else { while(fgets(line,sizeof(line),f)) fputs(line,stdout); fclose(f); }
        } else if (choice == 6) {
            char msg[TEXT_LEN]; read_line("Broadcast text: ",msg,sizeof(msg));
            for (int i=0;i<user_count && message_count<MAX_MESSAGES;i++) {
                Message m={0}; strcpy(m.sender,"ADMIN"); strcpy(m.receiver,users[i].phone);
                snprintf(m.text,sizeof(m.text),"[BROADCAST] %.480s",msg); timestamp_now(m.timestamp,sizeof(m.timestamp));
                m.delivered=1; messages[message_count++]=m;
            }
            save_messages(); puts("Broadcast saved to user message records.");
        } else if (choice == 7) {
            FILE *f=fopen(FILE_LOG,"r"); char line[300];
            if (!f) puts("No log entries.");
            else { while(fgets(line,sizeof(line),f)) fputs(line,stdout); fclose(f); }
        }
        if (choice) { puts("\nPress Enter to continue."); getchar(); }
    } while(choice);
}

int login(void) {
    char phone[PHONE_LEN], pass[PASS_LEN];
    read_line("Phone number (or admin): ", phone, sizeof(phone));
    if (strcmp(phone,"admin")==0) {
        read_password("Admin password: ",pass,sizeof(pass));
        if (strcmp(pass,"admin123")==0) { admin_dashboard(); return 0; }
        puts("Admin login failed."); return 0;
    }
    read_password("Password: ", pass, sizeof(pass));
    int idx=find_user(phone);
    if (idx<0 || strcmp(users[idx].password,pass)!=0) { puts("Incorrect phone number or password."); return 0; }
    if (users[idx].blocked) { puts("This account is blocked by the administrator."); return 0; }
    char pin[20]; read_line("Enter 6-digit verification PIN: ",pin,sizeof(pin));
    if (strcmp(pin,users[idx].pin)!=0) { puts("Verification failed."); return 0; }
    strcpy(current_phone,phone);
    log_event("User logged in");
    printf("Welcome, %s!\n",users[idx].name);
    return 1;
}

void report_user(void) {
    char phone[PHONE_LEN], reason[TEXT_LEN];
    read_line("Phone number to report: ",phone,sizeof(phone));
    read_line("Reason: ",reason,sizeof(reason));
    FILE *f=fopen(FILE_REPORTS,"a");
    if (f) { fprintf(f,"Reporter %s | Reported %s | %s\n",current_phone,phone,reason); fclose(f); puts("Report submitted."); }
    else puts("Could not save report.");
}

void open_chat(void) {
    char target[PHONE_LEN], text[TEXT_LEN];
    read_line("Enter contact phone number: ",target,sizeof(target));
    int idx=find_user(target);
    if (idx<0) { puts("Contact is not registered in this demo."); return; }
    if (strcmp(target,current_phone)==0) { puts("You cannot open a chat with yourself."); return; }
    printf("\n🔒 Messages are end-to-end encrypted (classroom simulation).\n");
    printf("Chat with %s | Last seen: simulated\n",users[idx].name);
    for (int i=0;i<message_count;i++) {
        if ((strcmp(messages[i].sender,current_phone)==0 && strcmp(messages[i].receiver,target)==0) ||
            (strcmp(messages[i].sender,target)==0 && strcmp(messages[i].receiver,current_phone)==0)) {
            printf("%s: %s %s\n",messages[i].sender,messages[i].text,
                   messages[i].seen?"✓✓ blue":messages[i].delivered?"✓✓ grey":"✓");
        }
    }
    puts("\n1. Send message  2. Search messages  3. Report contact  0. Back");
    int c=read_int("Select: ",0,3);
    if(c==1) {
        if(message_count>=MAX_MESSAGES){puts("Message storage full.");return;}
        read_line("Message: ",text,sizeof(text));
        if(!text[0]){puts("Empty message not sent.");return;}
        Message m={0}; strcpy(m.sender,current_phone); strcpy(m.receiver,target);
        strcpy(m.text,text); timestamp_now(m.timestamp,sizeof(m.timestamp)); m.delivered=1;
        messages[message_count++]=m; save_messages(); puts("Message sent. ✓✓ grey");
    } else if(c==2) {
        char key[100]; read_line("Keyword: ",key,sizeof(key)); int found=0;
        for(int i=0;i<message_count;i++)
            if((strcmp(messages[i].sender,current_phone)==0&&strcmp(messages[i].receiver,target)==0) ||
               (strcmp(messages[i].sender,target)==0&&strcmp(messages[i].receiver,current_phone)==0))
                if(strstr(messages[i].text,key)){printf("[%s] %s\n",messages[i].timestamp,messages[i].text);found=1;}
        if(!found) puts("No matching messages.");
    } else if(c==3) report_user();
}

void show_chats(void) {
    header("CHATS");
    int shown=0;
    for(int i=0;i<user_count;i++) if(strcmp(users[i].phone,current_phone)!=0) {
        char last[TEXT_LEN]="No messages";
        for(int j=message_count-1;j>=0;j--)
            if((strcmp(messages[j].sender,current_phone)==0&&strcmp(messages[j].receiver,users[i].phone)==0) ||
               (strcmp(messages[j].sender,users[i].phone)==0&&strcmp(messages[j].receiver,current_phone)==0)) {
                snprintf(last,sizeof(last),"%s",messages[j].text); break;
            }
        printf("%d. %s (%s) - %s\n",++shown,users[i].name,users[i].phone,last);
    }
    puts("0. Back");
    if(shown) { int n=read_int("Open chat number: ",0,shown); if(n) {
        /* Open the selected contact. */
        int k=0;
        for(int i=0;i<user_count;i++) {
            if(strcmp(users[i].phone,current_phone)!=0 && ++k==n) {
                /* open_chat asks for a phone number to keep the flow simple. */
                printf("Selected contact: %s (%s)\n", users[i].name, users[i].phone);
                break;
            }
        }
        open_chat();
    }}
    else { puts("No contacts yet. Register another demo user first."); }
}

void groups_menu(void) {
    header("GROUPS");
    puts("1. Create group\n2. List groups\n3. Open group / send message\n0. Back");
    int c=read_int("Select: ",0,3);
    if(c==1) {
        if(group_count>=MAX_GROUPS){puts("Group limit reached.");return;}
        Group g={0}; read_line("Group name: ",g.name,sizeof(g.name));
        read_line("Description: ",g.description,sizeof(g.description));
        strcpy(g.creator,current_phone); strcpy(g.members[0],current_phone); g.member_count=1;
        char p[PHONE_LEN];
        while(g.member_count<10) {
            read_line("Add member phone (blank to finish): ",p,sizeof(p));
            if(!p[0]) break;
            if(find_user(p)<0) puts("That user is not registered.");
            else if(g.member_count<10) strcpy(g.members[g.member_count++],p);
        }
        groups[group_count++]=g; save_groups(); puts("Group created.");
    } else if(c==2) {
        for(int i=0;i<group_count;i++) printf("%d. %s | members: %d\n",i+1,groups[i].name,groups[i].member_count);
    } else if(c==3) {
        if(!group_count){puts("No groups available.");return;}
        for(int i=0;i<group_count;i++) printf("%d. %s\n",i+1,groups[i].name);
        int n=read_int("Group number: ",1,group_count)-1;
        int member=0; for(int j=0;j<groups[n].member_count;j++) if(!strcmp(groups[n].members[j],current_phone)) member=1;
        if(!member){puts("You are not a member of this group.");return;}
        char msg[TEXT_LEN]; read_line("Group message (blank to cancel): ",msg,sizeof(msg));
        if(msg[0]) {
            for(int j=0;j<groups[n].member_count && message_count<MAX_MESSAGES;j++) {
                if(strcmp(groups[n].members[j],current_phone)) {
                    Message m={0}; strcpy(m.sender,current_phone); strcpy(m.receiver,groups[n].members[j]);
                    snprintf(m.text,sizeof(m.text),"[GROUP:%.45s] %.440s",groups[n].name,msg);
                    timestamp_now(m.timestamp,sizeof(m.timestamp)); m.delivered=1; messages[message_count++]=m;
                }
            }
            save_messages(); puts("Group message stored for group members.");
        }
    }
}

void status_menu(void) {
    header("STATUS");
    puts("1. Add text status\n2. View saved status\n3. Status privacy (simulation)\n0. Back");
    int c=read_int("Select: ",0,3);
    if(c==1) {
        char s[TEXT_LEN],ts[30]; read_line("Write your status: ",s,sizeof(s));
        FILE *f=fopen("statuses.txt","a");
        if(f){timestamp_now(ts,sizeof(ts));fprintf(f,"%s|%s|%s\n",current_phone,ts,s);fclose(f);puts("Status added.");}
    } else if(c==2) {
        FILE *f=fopen("statuses.txt","r"); char line[700];
        if(!f) puts("No statuses yet."); else {while(fgets(line,sizeof(line),f)) fputs(line,stdout);fclose(f);}
    } else if(c==3) puts("Status visibility: Everyone / My Contacts / Nobody (setting simulation).");
}

void calls_menu(void) {
    header("CALLS");
    puts("1. Simulate voice call\n2. Simulate video call\n3. View call history\n0. Back");
    int c=read_int("Select: ",0,3);
    if(c==1||c==2) {
        char p[PHONE_LEN]; read_line("Contact phone: ",p,sizeof(p));
        if(find_user(p)<0){puts("Contact not found.");return;}
        FILE *f=fopen("calls.txt","a");
        if(f){char ts[30];timestamp_now(ts,sizeof(ts));fprintf(f,"%s | %s | %s | Outgoing | simulated duration 00:15\n",ts,c==1?"Voice":"Video",p);fclose(f);}
        puts("Call simulation completed (no real audio/video connection).");
    } else if(c==3) {
        FILE *f=fopen("calls.txt","r");char line[300];
        if(!f)puts("No call history.");else{while(fgets(line,sizeof(line),f))fputs(line,stdout);fclose(f);}
    }
}

void ai_menu(void) {
    AI_Bot bot={"ConnectU AI"};
    header(bot.name);
    puts("Educational rule-based assistant. Not connected to a live AI model.");
    puts("1. Ask a question\n2. Smart replies\n3. Summarize chat (basic)\n4. Grammar helper\n5. Status caption idea\n0. Back");
    int c=read_int("Select: ",0,5);
    char input[TEXT_LEN];
    if(c==1) {
        read_line("You: ",input,sizeof(input));
        printf("%s: I received your question: \"%s\". For a detailed answer, connect an AI API in a future version.\n",bot.name,input);
    } else if(c==2) puts("Suggested replies: 1) Okay, thanks!  2) I will get back to you.  3) Sounds good!");
    else if(c==3) puts("Summary: This is a basic demo summary. A real AI model can summarize stored chat messages.");
    else if(c==4) {read_line("Enter a sentence: ",input,sizeof(input));printf("Grammar helper: %s\n",input);puts("(No automatic grammar model is connected.)");}
    else if(c==5) puts("Caption idea: Small moments, beautiful memories. ✨");
}

void settings_menu(void) {
    header("SETTINGS & PRIVACY");
    puts("1. Change display name\n2. Privacy settings\n3. App lock simulation\n4. Block/unblock contact\n5. Disappearing messages setting\n6. Chat backup export\n0. Back");
    int c=read_int("Select: ",0,6);
    if(c==1) {
        int i=find_user(current_phone); char name[NAME_LEN];
        read_line("New display name: ",name,sizeof(name));
        if(name[0]){strcpy(users[i].name,name);save_users();puts("Name updated.");}
    } else if(c==2) puts("Last seen / Profile photo / About / Status: Everyone, My Contacts, Nobody (privacy simulation).");
    else if(c==3) {
        char pin[20]; int i=find_user(current_phone);
        read_line("Enter your PIN to unlock: ",pin,sizeof(pin));
        puts(!strcmp(pin,users[i].pin)?"App unlocked. (PIN-based fingerprint simulation)":"Incorrect PIN.");
    } else if(c==4) {
        char p[PHONE_LEN];read_line("Contact phone: ",p,sizeof(p));int i=find_user(p);
        if(i<0)puts("Contact not found.");else{users[i].blocked=!users[i].blocked;save_users();puts(users[i].blocked?"Contact blocked.":"Contact unblocked.");}
    } else if(c==5) puts("Choose disappearing-message duration: 24 Hours / 7 Days / 90 Days (setting simulation).");
    else if(c==6) {
        char filename[100];read_line("Backup filename (example chat_backup.txt): ",filename,sizeof(filename));
        if(!filename[0])return;
        FILE *f=fopen(filename,"w");
        if(!f){puts("Could not create backup file.");return;}
        for(int i=0;i<message_count;i++)
            if(!strcmp(messages[i].sender,current_phone)||!strcmp(messages[i].receiver,current_phone))
                fprintf(f,"[%s] %s -> %s: %s\n",messages[i].timestamp,messages[i].sender,messages[i].receiver,messages[i].text);
        fclose(f);puts("Chat backup exported.");
    }
}

void user_menu(void) {
    int c;
    do {
        header("CHATS | STATUS | CALLS | AI | SETTINGS");
        puts("1. CHATS\n2. STATUS\n3. CALLS\n4. CONNECTU AI\n5. GROUPS\n6. SETTINGS\n7. REPORT A USER\n0. LOG OUT");
        c=read_int("Select tab: ",0,7);
        switch(c) {
            case 1: show_chats(); break;
            case 2: status_menu(); break;
            case 3: calls_menu(); break;
            case 4: ai_menu(); break;
            case 5: groups_menu(); break;
            case 6: settings_menu(); break;
            case 7: report_user(); break;
        }
        if(c){puts("\nPress Enter to return to menu.");getchar();}
    } while(c);
    current_phone[0]='\0';
}

int main(void) {
    load_data();
    welcome();
    for (;;) {
        puts("1. Register\n2. Login\n0. Exit");
        int c=read_int("Select: ",0,2);
        if(c==0) break;
        if(c==1) register_user();
        else if(c==2 && login()) user_menu();
        puts("");
    }
    save_users(); save_messages(); save_groups();
    puts("Thank you for using Mini WhatsApp - ConnectU!");
    return 0;
}
