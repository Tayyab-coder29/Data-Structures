#include <iostream>
#include <string>
using namespace std;

struct Post {
    string message;
    string privacy;
    string date;
    Post* next;
    Post* prev;
};

class SocialNetwork {
private:
    Post* head;
    Post* tail;

public:
    SocialNetwork() {
        head = tail = nullptr;
    }

    void newPost() {
        Post* post = new Post;

        cout << "Enter message (single word): ";
        cin >> post->message;

        cout << "Share with (Public/Friends/Private): ";
        cin >> post->privacy;

        cout << "Enter date (DD-MM-YYYY): ";
        cin >> post->date;

        post->next = nullptr;
        post->prev = tail;

        if (!head)
            head = post;
        else
            tail->next = post;

        tail = post;

        cout << "Post added successfully.\n";
    }

    void viewAllPosts() {
        if (!head) {
            cout << "No posts to show.\n";
            return;
        }

        Post* current = head;
        while (current) {
            displayPost(current);
            current = current->next;
        }
    }

    void viewNewerPosts() {
        if (!tail) {
            cout << "No posts to show.\n";
            return;
        }

        Post* current = tail;
        while (current) {
            displayPost(current);
            current = current->prev;
        }
    }

    void viewByPrivacy() {
        if (!head) {
            cout << "No posts to show.\n";
            return;
        }

        string filter;
        cout << "Enter privacy type (Public/Friends/Private): ";
        cin >> filter;

        Post* current = head;
        bool found = false;

        while (current) {
            if (current->privacy == filter) {
                displayPost(current);
                found = true;
            }
            current = current->next;
        }

        if (!found)
            cout << "No posts found with privacy: " << filter << endl;
    }

    void displayPost(Post* post) {
        cout << "\n---------------------------\n";
        cout << "Message: " << post->message << endl;
        cout << "Shared With: " << post->privacy << endl;
        cout << "Date: " << post->date << endl;
        cout << "---------------------------\n";

        char choice;
        do {
            cout << "\nPress N (Next), P (Previous), E (Edit), D (Delete), Q (Quit): ";
            cin >> choice;
            choice = toupper(choice);

            switch (choice) {
                case 'N':
                    if (post->next)
                        displayPost(post->next);
                    else
                        cout << "No next post.\n";
                    return;

                case 'P':
                    if (post->prev)
                        displayPost(post->prev);
                    else
                        cout << "No previous post.\n";
                    return;

                case 'E':
                    editPost(post);
                    break;

                case 'D':
                    deletePost(post);
                    return;

                case 'Q':
                    return;

                default:
                    cout << "Invalid option.\n";
            }
        } while (choice != 'Q');
    }

    void editPost(Post* post) {
        cout << "Enter new message: ";
        cin >> post->message;

        cout << "Enter new privacy (Public/Friends/Private): ";
        cin >> post->privacy;

        cout << "Enter new date: ";
        cin >> post->date;

        cout << "Post updated successfully.\n";
    }

    void deletePost(Post* post) {
        if (!post) return;

        if (post == head)
            head = post->next;
        if (post == tail)
            tail = post->prev;
        if (post->prev)
            post->prev->next = post->next;
        if (post->next)
            post->next->prev = post->prev;

        delete post;
        cout << "Post deleted successfully.\n";
    }

    void menu() {
        int choice;
        do {
            cout << "\n========== SOCIAL NETWORK ==========\n";
            cout << "1. New Post\n";
            cout << "2. View Posts\n";
            cout << "3. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    newPost();
                    break;

                case 2:
                    viewMenu();
                    break;

                case 3:
                    cout << "Exiting program...\n";
                    break;

                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 3);
    }

    void viewMenu() {
        int option;
        cout << "\n1. View All\n";
        cout << "2. View Newer Posts\n";
        cout << "3. View by Privacy\n";
        cout << "Enter your choice: ";
        cin >> option;

        switch (option) {
            case 1: viewAllPosts(); break;
            case 2: viewNewerPosts(); break;
            case 3: viewByPrivacy(); break;
            default: cout << "Invalid option.\n";
        }
    }
};

int main() {
    SocialNetwork sn;
    sn.menu();
    return 0;
}
