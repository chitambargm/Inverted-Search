#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

/* ------------------- Constants ------------------- */
#define SUCCESS 0
#define FAILURE -1

/* ------------------- Standard Libraries ------------------- */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/* ------------------- Linked List Node for File List ------------------- */
typedef struct node
{
    char str[30];           // Filename (up to 29 chars + '\0')
    struct node *link;      // Pointer to next file node
} Slist;

/* ------------------- Node for Sublist in Hash Table ------------------- */
typedef struct sub_node
{
    int word_count;         // Number of times the word occurs in this file
    char filename[30];      // Name of the file
    struct sub_node *link;  // Pointer to next sub_node for the same word
} sub_node;

/* ------------------- Node for Word List in Hash Table ------------------- */
typedef struct main_node
{
    int file_count;             // Number of files in which this word appears
    char word[30];              // The word itself
    struct main_node *main_link; // Pointer to next main_node (word) in the hash bucket
    struct sub_node *sub_link;  // Pointer to the list of files (sub_nodes) for this word
} main_node;

/* ------------------- Node for Hash Table ------------------- */
typedef struct hash_node
{
    unsigned int key;          // Hash key (usually index in table)
    struct main_node *link;    // Pointer to first main_node in this bucket
} hash_node;

/* ------------------- SLL (File List) Operations ------------------- */

/* Print all filenames in the linked list */
void print_list(Slist *head);

/* Check if a filename already exists in the list */
int is_duplicate(Slist *head, const char *filename);

/* Insert a filename at the end of the linked list */
int insert_at_last(Slist **head, char *data);

/* ------------------- Database Operations ------------------- */

/* Build the inverted index from the file list */
void create_database(Slist *head, hash_node arr[]);

/* Display the hash table (words and files) */
void display_database(hash_node arr[]);

/* Save the database (hash table) to a file */
void save_database(hash_node arr[]);

/* Search for a word in the database and show results */
void search_database(hash_node arr[]);

/* Update database from a saved file and manage file list */
int update_database(hash_node arr[], Slist **head);

#endif  // INVERTED_SEARCH_H
