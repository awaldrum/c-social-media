#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

int main() {
    printf("\n=== Creating users ===\n");
    User* user1 = create_user("Alice", "alice@example.com");
    User* user2 = create_user("Bob", "bob@example.com");
    User* user3 = create_user("Charlie", "charlie@example.com");
    User* user4 = create_user("David", "david@example.com");
    User* user5 = create_user("Eve", "eve@example.com");

    printf("\n=== Making friend connections ===\n");
    add_friend(user1, user2);  // Alice - Bob
    add_friend(user1, user3);  // Alice - Charlie
    add_friend(user2, user4);  // Bob - David
    add_friend(user3, user4);  // Charlie - David
    add_friend(user4, user5);  // David - Eve

    printf("\n=== Testing printFriends ===\n");
    printf("Alices friends: ");
    print_friends(user1);
    printf("Bobs friends: ");
    print_friends(user2);
    printf("Davids friends: ");
    print_friends(user4);

    printf("\n=== Testing mutual_friends ===\n");
    printf("Mutual friends between Bob and Charlie: ");
    User** mutuals1 = mutual_friends(user2, user3);
    print_mutual_friends(mutuals1);

    printf("Mutual friends between Alice and David: ");
    User** mutuals2 = mutual_friends(user1, user4);
    print_mutual_friends(mutuals2);

    printf("\n=== Testing user information changes ===\n");
    printf("Changing Bobs name and email...\n");
    change_user_name(user2, "Robert");
    change_user_email(user2, "robert@example.com");
    
    printf("\nBobs updated information:\n");
    printf("Name: %s\n", user2->name);
    printf("Email: %s\n", user2->email);

    printf("\n=== Testing posts and likes ===\n");
    Post* post1 = new_post(user1, "Hello, this is my first post!");
    Post* post2 = new_post(user2, "Hi everyone, Bob here!");
    Post* post3 = new_post(user4, "Davids thoughts on the weather...");
    Post* post4 = new_post(user5, "Eves secret post!");
    
    add_like(post1, user2);  // Bob likes Alices post
    add_like(post1, user4);  // David likes Alices post
    add_like(post2, user1);  // Alice likes Bobs post
    
    printf("\n=== Displaying Alices feed ===\n");
    printf("(Should see posts from Bob but not Eve)\n");
    display_feed(user1);
    
    printf("\n=== Displaying Eves feed ===\n");
    printf("(Should see posts from David but not Alice)\n");
    display_feed(user5);
    
    printf("\n=== Testing user search ===\n");
    printf("Searching for user Robert by name...\n");
    User* foundUser1 = search_user_by_name("Robert");
    if (foundUser1 != NULL) {
        printf("Found user: %s (%s)\n", foundUser1->name, foundUser1->email);
    } else {
        printf("User not found by name!\n");
    }

    printf("\nSearching for user by email eve@example.com...\n");
    User* foundUser2 = search_user_by_email("eve@example.com");
    if (foundUser2 != NULL) {
        printf("Found user: %s (%s)\n", foundUser2->name, foundUser2->email);
    } else {
        printf("User not found by email!\n");
    }

    printf("\nTrying to search for a non-existent user...\n");
    User* notFound = search_user_by_name("Frank");
    if (notFound != NULL) {
        printf("Unexpectedly found a user!\n");
    } else {
        printf("Correctly reported that user does not exist\n");
    }

    printf("\n=== Testing chat system ===\n");
    // Test messaging between friends
    printf("Testing chat between Alice and Robert (friends):\n");
    create_message(user1, user2, "Hi Robert! How are you?");
    create_message(user2, user1, "Hey Alice! Im good, thanks!");
    create_message(user1, user2, "Glad to hear that!");
    
    // Display the chat from both sides
    printf("\nViewing chat from Alices side:\n");
    display_chat(user1, user2);
    printf("\nViewing chat from Roberts side:\n");
    display_chat(user2, user1);
    
    // Test messaging between non-friends
    printf("\nTesting chat between Alice and Eve (not friends):\n");
    create_message(user1, user5, "Hi Eve!");  // Should fail
    
    printf("\n=== Testing delete_user ===\n");
    printf("Deleting Charlie...\n");
    delete_user(user3);
    
    printf("Alices friends after Charlies deletion: ");
    print_friends(user1);
    printf("Davids friends after Charlies deletion: ");
    print_friends(user4);

    return 0;
}
