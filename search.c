#include "inverted_search.h"
#include <ctype.h>
#include <string.h>
#include <stdio.h>

#define SIZE 28   // Total hash buckets: 0–25 letters, 26 digits, 27 punctuation

/* ------------------- Search Word in Database ------------------- */
void search_database(hash_node arr[])
{
    char word[50];  // Buffer to store user input word
    printf("Enter the word: ");
    scanf("%s", word);

    int ind;         // Hash index for the word
    char first = word[0];  // First character of the word

    // ---------------------------
    // Hash index calculation
    // ---------------------------
    if (isalpha(first))          // Letter a-z or A-Z
    {
        ind = tolower(first) - 'a';  // a→0, b→1, ..., z→25
    }
    else if (isdigit(first))      // Digits 0-9
    {
        ind = 26;                  // Bucket for digits
    }
    else                          // Punctuation or symbols
    {
        ind = 27;                  // Bucket for punctuation
    }

    // ---------------------------
    // Safety check: valid index
    // ---------------------------
    if (ind < 0 || ind > 27)
    {
        printf("Invalid hash index for word '%s'\n", word);
        return;
    }

    // ---------------------------
    // Traverse the database (main_node list in hash bucket)
    // ---------------------------
    main_node *search_temp1 = arr[ind].link;
    int found = 0;  // Flag to track if word is found

    while (search_temp1 != NULL)
    {
        if (strcmp(search_temp1->word, word) == 0)  // Word found
        {
            found = 1;
            printf("\nWord: %s\n", word);
            printf("Index: %d\n", ind);   // Shows bucket index
            printf("Found in %d file(s):\n", search_temp1->file_count);
            printf("---------------------------------\n");

            // Traverse sub_node list to show each file and word count
            sub_node *search_temp2 = search_temp1->sub_link;
            while (search_temp2 != NULL)
            {
                printf("%s: %d time(s)\n",
                       search_temp2->filename, search_temp2->word_count);
                printf("-----------------------------\n");
                search_temp2 = search_temp2->link;
            }
            break;  // Stop searching after finding the word
        }
        search_temp1 = search_temp1->main_link;  // Move to next main_node
    }

    // Word not found case
    if (!found)
    {
        printf("Word '%s' not found in the database.\n", word);
    }
}
