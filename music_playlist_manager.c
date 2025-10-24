#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a Song node in the linked list
struct Song {
    char title[100];
    char artist[100];
    float duration;
    struct Song *next;
};

// Structure for Stack (Undo last added song)
struct Stack {
    char title[100];
    struct Stack *next;
};

// Structure for Queue (Play next song)
struct Queue {
    char title[100];
    struct Queue *next;
};

// Function prototypes
struct Song* addSong(struct Song *head, char title[], char artist[], float duration, struct Stack **undoStack);
void displayPlaylist(struct Song *head);
struct Song* deleteSong(struct Song *head, char title[]);
void searchSong(struct Song *head, char title[]);
void enqueue(struct Queue **front, struct Queue **rear, char title[]);
void playNext(struct Queue **front, struct Queue **rear);
void push(struct Stack **undoStack, char title[]);
void undoLastAction(struct Song **head, struct Stack **undoStack);
void clearInputBuffer();

int main() {
    struct Song *head = NULL;
    struct Stack *undoStack = NULL;
    struct Queue *front = NULL, *rear = NULL;
    int choice;
    char title[100], artist[100];
    float duration;

    printf("====================================\n");
    printf("     MUSIC PLAYLIST MANAGER (C)\n");
    printf("====================================\n");

    while (1) {
        printf("\n---------- MAIN MENU ----------\n");
        printf("1. Add Song to Playlist\n");
        printf("2. Display Playlist\n");
        printf("3. Search Song\n");
        printf("4. Delete Song\n");
        printf("5. Add to Play Queue\n");
        printf("6. Play Next Song\n");
        printf("7. Undo Last Action\n");
        printf("8. Exit\n");
        printf("-------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                printf("\nEnter song title: ");
                scanf(" %[^\n]", title);
                printf("Enter artist: ");
                scanf(" %[^\n]", artist);
                printf("Enter duration (in mins): ");
                scanf("%f", &duration);
                head = addSong(head, title, artist, duration, &undoStack);
                printf("Song added successfully!\n");
                break;

            case 2:
                displayPlaylist(head);
                break;

            case 3:
                printf("\nEnter song title to search: ");
                scanf(" %[^\n]", title);
                searchSong(head, title);
                break;

            case 4:
                printf("\nEnter song title to delete: ");
                scanf(" %[^\n]", title);
                head = deleteSong(head, title);
                break;

            case 5:
                printf("\nEnter song title to add to play queue: ");
                scanf(" %[^\n]", title);
                enqueue(&front, &rear, title);
                break;

            case 6:
                playNext(&front, &rear);
                break;

            case 7:
                undoLastAction(&head, &undoStack);
                break;

            case 8:
                printf("\nExiting Music Playlist Manager...\nThank you for using the app!\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Function to add a song (Linked List + push to Undo Stack)
struct Song* addSong(struct Song *head, char title[], char artist[], float duration, struct Stack **undoStack) {
    struct Song *newSong = (struct Song *)malloc(sizeof(struct Song));
    strcpy(newSong->title, title);
    strcpy(newSong->artist, artist);
    newSong->duration = duration;
    newSong->next = NULL;

    if (head == NULL)
        head = newSong;
    else {
        struct Song *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newSong;
    }

    push(undoStack, title);
    return head;
}

// Function to display all songs
void displayPlaylist(struct Song *head) {
    if (head == NULL) {
        printf("\nPlaylist is empty.\n");
        return;
    }

    printf("\n------ Current Playlist ------\n");
    struct Song *temp = head;
    int i = 1;
    while (temp != NULL) {
        printf("%d. %s - %s (%.2f mins)\n", i, temp->title, temp->artist, temp->duration);
        temp = temp->next;
        i++;
    }
    printf("------------------------------\n");
}

// Function to search a song by title
void searchSong(struct Song *head, char title[]) {
    struct Song *temp = head;
    int found = 0;

    while (temp != NULL) {
        if (strcmp(temp->title, title) == 0) {
            printf("\nSong Found:\n");
            printf("Title: %s\nArtist: %s\nDuration: %.2f mins\n", temp->title, temp->artist, temp->duration);
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (!found)
        printf("\nSong not found in playlist.\n");
}

// Function to delete a song
struct Song* deleteSong(struct Song *head, char title[]) {
    struct Song *temp = head, *prev = NULL;

    if (head == NULL) {
        printf("\nPlaylist is empty.\n");
        return head;
    }

    while (temp != NULL && strcmp(temp->title, title) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nSong not found.\n");
        return head;
    }

    if (prev == NULL)
        head = head->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Song '%s' deleted successfully.\n", title);
    return head;
}

// Queue Enqueue
void enqueue(struct Queue **front, struct Queue **rear, char title[]) {
    struct Queue *newNode = (struct Queue *)malloc(sizeof(struct Queue));
    strcpy(newNode->title, title);
    newNode->next = NULL;

    if (*rear == NULL) {
        *front = *rear = newNode;
    } else {
        (*rear)->next = newNode;
        *rear = newNode;
    }
    printf("Added to play queue: %s\n", title);
}

// Play next song (Dequeue)
void playNext(struct Queue **front, struct Queue **rear) {
    if (*front == NULL) {
        printf("\nPlay queue is empty.\n");
        return;
    }

    struct Queue *temp = *front;
    printf("\nNow Playing: %s\n", temp->title);
    *front = (*front)->next;

    if (*front == NULL)
        *rear = NULL;

    free(temp);
}

// Stack Push (for Undo)
void push(struct Stack **undoStack, char title[]) {
    struct Stack *newNode = (struct Stack *)malloc(sizeof(struct Stack));
    strcpy(newNode->title, title);
    newNode->next = *undoStack;
    *undoStack = newNode;
}

// Undo last added song (Pop)
void undoLastAction(struct Song **head, struct Stack **undoStack) {
    if (*undoStack == NULL) {
        printf("\nNo actions to undo.\n");
        return;
    }

    char lastTitle[100];
    strcpy(lastTitle, (*undoStack)->title);
    *undoStack = (*undoStack)->next;

    *head = deleteSong(*head, lastTitle);
    printf("Undo successful: Removed last added song '%s'.\n", lastTitle);
}

// Utility to clear buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
