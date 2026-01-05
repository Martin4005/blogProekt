#include <stdio.h>
#include <stdlib.h>
#include "cs50.h"
#include <string.h>
#include <time.h>

struct Blog {
    string title;
    string story;
    string author;
    time_t date;
};
struct Account {
    string name;
    string email;
    string password;
    int blog_count;
    struct Blog personalBlogs[50];
};
struct Account accounts[50];
struct Blog recentBlogs[2500];
int global_user_count=0;
int appBlogCount=0;
bool entered=false;
int currentAccount;

void create();
void login();
void startingMenu();
void createBlog();
void signOut();
void printBlog(struct Blog blog);
void printProfile();
void exploreBlogs();
void mostRecent();
void myAcc();

int main(void) {
    while (true) {
        entered = false;
        do {
            printf("1. Sign in\n");
            printf("2. Create an account\n");
            printf("3. Exit\n");
            int choice = get_int("Select option: ");

            switch (choice) {
                case 1:
                    login();
                    break;
                case 2:
                    create();
                    break;
                case 3:

                    printf("Goodbye!\n");
                    return 0;
                default:
                    printf("Invalid choice!\n");
            }
        } while (entered == false);


        startingMenu();
    }
}

void create() {
    if (global_user_count >= 50) {
        printf("Database is full!\n");
        return;
    }
    string name=get_string("Please select your name:");
    for (int i=0;i<global_user_count;i++) {
        if (strcmp(accounts[i].name,name)==0) {
            printf("This username has been already used!\n");
            return;
        }
    }
        accounts[global_user_count].name=name;
    string email=get_string("Please enter your email:");
    for (int i=0;i<global_user_count;i++) {
        if (strcmp(accounts[i].email,email)==0) {
            printf("This email has been already used!\n");
            return;
        }
    }
    accounts[global_user_count].email=email;
    string password=get_string("Please enter your password:");
    accounts[global_user_count].password=password;
    accounts[global_user_count].blog_count=0;
    global_user_count++;

}
void login() {
    int currentI=-1;
    string password="";
    string name=get_string("Please select your name:");
    for(int i=0;i<global_user_count;i++) {
        if(strcmp(accounts[i].name,name)==0) {
            password=accounts[i].password;
            currentI=i;
            break;
        }

    }
    string password_byUser=get_string("Please enter your password:");
    if (currentI!=-1 && strcmp(password, password_byUser)==0) {
        printf("Login successful\n");
        entered=true;
        currentAccount=currentI;

    }
    else {
        printf("Incorrect username or password\n");
    }
}
void startingMenu() {
    do {
        printf("1.Create a blog\n");
        printf("2.Explore other blogs\n");
        printf("3.My Account\n");
        printf("4.Sign out\n");
        printf("5.Exit\n");
        int choice=get_int("");

        switch (choice) {
            case 1: createBlog();
                break;
            case 2: exploreBlogs();
                break;
           case 3: myAcc();
                break;
            case 4: signOut();
                break;
            case 5:exit(0);
            default: ;
        }

    }while (entered!=false);
}
void createBlog() {
    if (accounts[currentAccount].blog_count>=50) {
        printf("Your account is full!\n");
        return;
    }
    struct Blog blog;
    blog.title=NULL;
    blog.story=NULL;
    blog.author=accounts[currentAccount].name;
    printf("1.Write a blog\n");
    printf("2.Import from a file\n");
    int choice=get_int("Select an option:");

    if (choice==1)
        {
        blog.title=get_string("Enter title\n");
        blog.story=get_string("Enter story\n");
        }
    else if (choice==2) {
        string fileName=get_string("Enter the name of the file: ");
        FILE *file=fopen(fileName,"r");

        if(file==NULL) {
            printf("ERROR! File not found!\n");
            return;
        }

        char titleBuffer[200];
        if (fgets(titleBuffer,200,file)!=NULL) {
            titleBuffer[strcspn(titleBuffer,"\n")]=0;
            blog.title = strdup(titleBuffer);
        }else {
            printf("File is empty!\n");
            fclose(file);
            return;
        }

        char storyBuffer[5000];
        unsigned long long bytesRead=fread(storyBuffer,1,sizeof(storyBuffer)-1,file);
        if (bytesRead>0) {
            storyBuffer[bytesRead]='\0';
            blog.story=strdup(storyBuffer);
        }else {
            printf("No content.");
        }
        fclose(file);
        printf("File loaded succesfully!\n");
    }
    else {
        printf("Invalid choice!\n");
        return;
    }

    blog.date=time(NULL);
    accounts[currentAccount].personalBlogs[accounts[currentAccount].blog_count]=blog;
    accounts[currentAccount].blog_count++;
    if (appBlogCount<2500) {
        recentBlogs[appBlogCount]=blog;
        appBlogCount++;
    }
}
void printBlog(struct Blog blog) {
    string timeString = ctime(&blog.date);
    printf("%s\n", blog.title);
    printf("\n");
    printf("%s\n", blog.story);
    printf("\n");
    printf("Date: %s", timeString);
    printf("-------------------------\n");
    printf("Author: %s\n", blog.author);
}
void signOut() {
    entered=false;
    currentAccount=-1;
}
void exploreBlogs() {
    printf("1.Explore by profile\n");
    printf("2.Most recent\n");
    printf("3.Cancel\n");
    int choice=get_int("Select an option:");
    switch (choice) {
        case 1:printProfile();
            break;
            case 2:mostRecent();
            break;
            case 3:
            return;
            default: printf("Invalid choice!\n");
            break;
    }
}
void printProfile() {
    for (int i=0;i<global_user_count;i++) {
    printf("%s\n",accounts[i].name);
  }
    string name=get_string("Please select an account: ");
    bool found=false;
    for (int i=0;i<global_user_count;i++) {
        if (strcmp(accounts[i].name,name)==0) {
            found=true;
            if (accounts[i].blog_count==0) {
                printf("No blogs found!\n");
            }
            for (int j=0;j<accounts[i].blog_count;j++) {
                printBlog(accounts[i].personalBlogs[j]);
                printf("%d of %d\n",j+1,accounts[i].blog_count);
                if (j+1==accounts[i].blog_count) {
                    return;
                }
                char nextBlog=get_char("Next:(Enter Y)");
                if (nextBlog=='Y') {
                    continue;
                }
                else {
                    break;

                }
            }
        }

    }
    if (found==false) {
        printf("No account found!\n");
    }
}
void mostRecent() {
    if (appBlogCount==0) {
        printf("No blogs found!\n");
        return;
    }
    int feedOf5=0;
    for (int i=appBlogCount-1;i>=0;i--) {
        printBlog(recentBlogs[i]);
        feedOf5++;
        if (feedOf5==5) {
            char choice=get_char("Another 5 blogs?:");
            if (choice=='Y'||choice=='y') {
                feedOf5=0;
                continue;

            }
            else {
                break;
            }
        }
    }

}
void myAcc() {
    if (accounts[currentAccount].blog_count==0) {
        printf("No blogs found!\n");
        return;
    }
    for (int i=0;i<accounts[currentAccount].blog_count;i++) {
        printBlog(accounts[currentAccount].personalBlogs[i]);
    }
    printf("You have succesfully printed all of your blogs!");
}
