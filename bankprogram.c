#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#define MAX_MEMBERS 100
#define MAX_NAME 100
#define MAX_PASSWORD 30
#define MAX_USERNAME 30
#define MAX_EMAIL 50
#define MAX_PHONE 15
struct bank{
    char name[MAX_NAME];
    char dob[15];
    char gender;
    long long account_no;
    char email[MAX_EMAIL];
    char phone[MAX_PHONE];
    char user_name[MAX_USERNAME];
    char pass[MAX_PASSWORD];
    double balance;
    int atm_pin;
    int is_active;
};
struct bank member[MAX_MEMBERS];
int total_members=0;
void display_main_menu();
void display_user_menu();
int register_member();
int login_user();
void view_account_info(int index);
void deposit_money(int index);
void withdraw_money(int index);
void save_to_file();
void load();
void info_verify();
int validate_email(char email[]);
int validate_phone(char phone[]);
int validate_password(char pass[]);
int find_user(char user_name[]);
long long account_number();
void clear_input_buffer();
int main()
{
    int choice;
    load();
    time_t currentTime;
    time(&currentTime);
    printf("\n          %s",ctime(&currentTime));
    printf("\n========================================");
    printf("\n         RESERVE BANK OF INDIA");
    printf("\n========================================");
    while(1){
        display_main_menu();
        printf("ENTER YOUR CHOICE: ");
        scanf("%d", &choice);
        clear_input_buffer();
        switch(choice){
            case 1:{
                printf("\n========================================");
                printf("\n             MEMBER REGISTRATION");
                printf("\n========================================");
                if(register_member())
                {
                    printf("REGISTRATION SUCCESSFUL!!\n");
                    save_to_file();
                }else
                {
                    printf("REGISTRATION FAILED!!\n");
                }
                break;
            }
            case 2:
                {
                   printf("\n--- LOGIN ---\n");
                    int user_index = login_user();
                    if (user_index != -1) {
                        printf("LOGIN SUCCESSFUL! WELCOME %s\n", member[user_index].name);
                        int user_choice;
                        do {
                            display_user_menu();
                            printf("ENTER YOUR CHOICE: ");
                            scanf("%d", &user_choice);
                            clear_input_buffer();
                            switch (user_choice) {
                                case 1:
                                    view_account_info(user_index);
                                    break;
                                case 2:
                                    deposit_money(user_index);
                                    save_to_file();
                                    break;
                                case 3:
                                    withdraw_money(user_index);
                                    save_to_file();
                                    break;
                                case 4:
                                    printf("LOGGED OUT SUCCESSFULLY!\n");
                                    break;
                                default:
                                    printf("INVALID CHOICE...\n");
                            }
                            if (user_choice != 4) {
                                printf("\nPRESS ENTER TO CONTINUE...");
                                getchar();
                            }
                        } while (user_choice != 4);
                    } else {
                        printf("INVALID USER OR PASSWORD!\n");
                    }
                    break;
                }
                case 3:
                    {
                        printf("THANK YOU FOR USING OUR BANK!\n");
                        save_to_file();
                        exit(0);
                    }
                default:{
                    printf("INVALID CHOICE! PLEASE TRY AGAIN.\n");
                }
            }
            printf("\nPRESS ENTER TO CONTINUE.....");
            getchar();
        }
        return 0;
    }
void save_to_file() {
    FILE *file = fopen("bank_420_data.txt", "w");
    if (file == NULL) {
        printf("ERROR: CANNOT SAVE DATA TO FILE!\n");
        return;
    }

    fprintf(file, "%d\n", total_members);

    for (int i = 0; i < total_members; i++) {
        fprintf(file, "%s|%s|%c|%lld|%s|%s|%s|%s|%.2f|%d|%d\n",
                member[i].name,
                member[i].dob,
                member[i].gender,
                member[i].account_no,
                member[i].email,
                member[i].phone,
                member[i].user_name,
                member[i].pass,
                member[i].balance,
                member[i].atm_pin,
                member[i].is_active);
    }

    fclose(file);
}
void load() {
    FILE *file = fopen("bank_420_data.txt", "r");
    if (file == NULL) {
        printf("NO EXISTING DATA FOUND. STARTING FRESH.\n");
        return;
    }
    fscanf(file, "%d", &total_members);
    for (int i = 0; i < total_members; i++) {
        fscanf(file, "%[^|]|%[^|]|%c|%lld|%[^|]|%[^|]|%[^|]|%[^|]|%lf|%d|%d\n",
               member[i].name,
               member[i].dob,
               &member[i].gender,
               &member[i].account_no,
               member[i].email,
               member[i].phone,
               member[i].user_name,
               member[i].pass,
               &member[i].balance,
               &member[i].atm_pin,
               &member[i].is_active);
    }
    fclose(file);
    printf("LOADED %d EXISTING MEMBERS.\n", total_members);
}
void display_main_menu() {
    printf("\n==========================================\n");
    printf("              MAIN MENU\n");
    printf("==========================================\n");
    printf("1. REGISTER NEW MEMBER\n");
    printf("2. LOGIN\n");
    printf("3. EXIT\n");
    printf("==========================================\n");
}
void display_user_menu() {
    printf("\n==========================================\n");
    printf("              USER MENU\n");
    printf("==========================================\n");
    printf("1. VIEW ACCOUNT INFORMATION\n");
    printf("2. DEPOSIT MONEY\n");
    printf("3. WITHDRAW MONEY\n");
    printf("4. LOGOUT\n");
    printf("==========================================\n");
}
int register_member()
{
    if(total_members>=MAX_MEMBERS)
    {
        printf("\nSORRY!! MAXIMUM LIMIT OF THE BANK IS REACHED!");
        printf("\nTHANK YOU! COME AGAIN!");
        return 0;
    }
    struct bank new_member;
    char confirm_pass[MAX_PASSWORD];
    printf("ENTER YOUR NAME: ");
    fgets(new_member.name,MAX_NAME,stdin);
    new_member.name[strlen(new_member.name)-1]='\0';
    printf("ENTER DATE OF BIRTH (DD/MM/YYYY): ");
    fgets(new_member.dob, 15, stdin);
    new_member.dob[strlen(new_member.dob) - 1] = '\0';
    printf("ENTER YOUR GENDER (M/F): ");
    scanf("%c", &new_member.gender);
    new_member.gender = toupper(new_member.gender);
    clear_input_buffer();
    printf("ENTER YOUR EMAIL ID: ");
    fgets(new_member.email, MAX_EMAIL, stdin);
    new_member.email[strlen(new_member.email) - 1] = '\0';
    if(!validate_email(new_member.email))
    {
        printf("INVALID EMAIL!\n");
        return 0;
    }
    printf("ENTER YOUR PHONE NUMBER: ");
    fgets(new_member.phone, MAX_PHONE, stdin);
    new_member.phone[strlen(new_member.phone) - 1] = '\0';
    if(!validate_phone(new_member.phone))
    {
        printf("INVALID PHONE NUMBER!\n");
        return 0;
    }
    printf("ENTER A USER NAME: ");
    fgets(new_member.user_name, MAX_USERNAME, stdin);
    new_member.user_name[strlen(new_member.user_name) - 1] = '\0';
    if (find_user(new_member.user_name) != -1) {
        printf("USER NAME ALREADY EXISTS!\n");
        return 0;
    }
    printf("ENTER A PASSWORD (MIN OF 8 CHARACTERS): ");
    fgets(new_member.pass, MAX_PASSWORD, stdin);
    new_member.pass[strlen(new_member.pass) - 1] = '\0';
    if (!validate_password(new_member.pass)) {
        printf("INVALID PASSWORD!\n");
        return 0;
    }
    printf("CONFIRM PASSWORD: ");
    fgets(confirm_pass, MAX_PASSWORD, stdin);
    confirm_pass[strlen(confirm_pass) - 1] = '\0';
    if (strcmp(new_member.pass, confirm_pass) != 0) {
        printf("PASSWORD DOES NOT MATCH!\nPLEASE RECHECK THE PASSWORD!\n");
        return 0;
    }
    printf("SET ATM PIN (4 DIGIT): ");
    scanf("%d", &new_member.atm_pin);
    clear_input_buffer();
    if (new_member.atm_pin < 1000 || new_member.atm_pin > 9999) {
        printf("INVALID PIN!\n");
        return 0;
    }
    int confirm_pin;
    printf("CONFIRM ATM PIN: ");
    scanf("%d", &confirm_pin);
    clear_input_buffer();
    if (new_member.atm_pin != confirm_pin) {
        printf("PIN MISMATCH! PLEASE TRY AGAIN.\n");
        return 0;
    }
    printf("PIN SET SUCCESSFULLY!\n");
    new_member.account_no=account_number();
    new_member.balance=0.0;
    new_member.is_active=1;
    printf("\n--- VERIFY YOUR INFORMATION ---\n");
    printf("NAME: %s\n", new_member.name);
    printf("DATE OF BIRTH: %s\n", new_member.dob);
    printf("GENDER: %c\n", new_member.gender);
    printf("ACCOUNT NUMBER: %lld\n", new_member.account_no);
    printf("EMAIL: %s\n", new_member.email);
    printf("PHONE: %s\n", new_member.phone);
    printf("USERNAME: %s\n", new_member.user_name);
    char confirm;
    printf("\nIS THIS INFORMATION CORRECT? (Y/N): ");
    scanf("%c", &confirm);
    clear_input_buffer();
    if (toupper(confirm) == 'Y') {
        member[total_members] = new_member;
        total_members++;
        printf("ACCOUNT CREATED SUCCESSFULLY!\n");
        printf("YOUR ACCOUNT NUMBER: %lld\n", new_member.account_no);
        return 1;
    } else {
        printf("REGISTRATION CANCELLED.\n");
        return 0;
    }
}
int login_user()
{
    char user_name[MAX_USERNAME];
    char pass[MAX_PASSWORD];
    printf("ENTER THE USER NAME: ");
    fgets(user_name,MAX_USERNAME,stdin);
    user_name[strlen(user_name)-1]='\0';
    printf("ENTER THE PASSWORD: ");
    fgets(pass,MAX_PASSWORD,stdin);
    pass[strlen(pass)-1]='\0';
    int user_index=find_user(user_name);
    if(user_index!=-1&&strcmp(member[user_index].pass,pass)==0)
    {
        return user_index;
    }
    return -1;
}
int validate_email(char email[]) {
    int len = strlen(email);
    if (len < 5) return 0;
    int at_found = 0;
    int dot_found = 0;
    for (int i = 0; i < len; i++) {
        if (email[i] == '@') {
            if (at_found || i == 0 || i == len - 1) return 0;
            at_found = 1;
        } else if (email[i] == '.' && at_found) {
            if (i == len - 1) return 0;
            dot_found = 1;
        }
    }
    return at_found && dot_found;
}
int validate_phone(char phone[]) {
    if (strlen(phone) != 10) return 0;

    for (int i = 0; i < 10; i++) {
        if (!isdigit(phone[i])) return 0;
    }

    return 1;
}
int validate_password(char password[]) {
    return strlen(password) >= 8;
}
int find_user(char username[]) {
    for (int i = 0; i < total_members; i++) {
        if (strcmp(member[i].user_name, username) == 0) {
            return i;
        }
    }
    return -1;
}
long long account_number() {
    static long long base_number = 0000000000LL;
    return base_number + total_members;
}
void clear_input_buffer() {
    while (getchar() != '\n');
}
void view_account_info(int index) {
    printf("\n--- ACCOUNT INFORMATION ---\n");
    printf("NAME: %s\n", member[index].name);
    printf("DATE OF BIRTH: %s\n", member[index].dob);
    printf("GENDER: %c\n", member[index].gender);
    printf("ACCOUNT NUMBER: %lld\n", member[index].account_no);
    printf("EMAIL: %s\n", member[index].email);
    printf("PHONE: %s\n", member[index].phone);
    printf("USERNAME: %s\n", member[index].user_name);
    printf("CURRENT BALANCE: Rs. %.2f\n", member[index].balance);
    printf("ACCOUNT STATUS: %s\n", member[index].is_active ? "ACTIVE" : "INACTIVE");
}
void deposit_money(int index) {
    double amount;
    printf("CURRENT BALANCE: Rs. %.2f\n", member[index].balance);
    printf("ENTER AMOUNT TO DEPOSIT: Rs. ");
    scanf("%lf", &amount);
    clear_input_buffer();

    if (amount <= 0) {
        printf("INVALID AMOUNT! AMOUNT MUST BE POSITIVE.\n");
        return;
    }

    member[index].balance += amount;
    printf("Rs. %.2f DEPOSITED SUCCESSFULLY!\n", amount);
    printf("NEW BALANCE: Rs. %.2f\n", member[index].balance);
}
void withdraw_money(int index) {
    double amount;
    int pin;

    printf("CURRENT BALANCE: Rs. %.2f\n", member[index].balance);
    printf("ENTER THE AMOUNT TO WITHDRAW: Rs. ");
    scanf("%lf", &amount);
    clear_input_buffer();

    if (amount <= 0) {
        printf("INVALID AMOUNT!\n");
        return;
    }

    if (amount > member[index].balance) {
        printf("INSUFFICIENT FUNDS!\n");
        return;
    }

    printf("ENTER YOUR PIN: ");
    scanf("%d", &pin);
    clear_input_buffer();

    if (pin != member[index].atm_pin) {
        printf("INVALID PIN!\n");
        return;
    }

    member[index].balance -= amount;
    printf("Rs. %.2f WITHDRAWN SUCCESSFULLY!\n", amount);
    printf("NEW BALANCE: Rs. %.2f\n", member[index].balance);
}
void info_verify() {
    // This function can be used for additional verification if needed
    printf("VERIFYING INFORMATION...\n");
}
