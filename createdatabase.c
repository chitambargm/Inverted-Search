#include "inverted_search.h"
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/* ------------------- Create Inverted Index ------------------- */
void create_database(Slist *head, hash_node arr[])
{
    Slist *temp = head;  // Pointer to traverse the linked list of valid files

    while (temp != NULL)  // Process each file in the list
    {
        FILE *fp = fopen(temp->str, "r");  // Open current file
        if (fp == NULL)  // File cannot be opened
        {
            printf("%s file could not be opened\n", temp->str);
            temp = temp->link;
            continue;  // Move to next file
        }

        char word[50];  // Buffer to store each word

        while (fscanf(fp, "%s", word) != EOF)  // Read word by word
        {
            int index;         // Index in hash table (0-27)
            char first = word[0];  // First character of the word

            // ---------------------------
            // Index calculation
            // ---------------------------
            if (isalpha(first))             // Letters a-z or A-Z
                index = tolower(first) - 'a';   // a->0, b->1, ..., z->25
            else if (isdigit(first))        // Digits 0-9
                index = 26;
            else                             // Punctuation or other symbols
                index = 27;

            if (index < 0 || index > 27)  // Skip invalid characters
                continue;

            /* ---------------------------
               CASE 1: Empty slot in hash table
               Create main_node for word and sub_node for file
               --------------------------- */
            if (arr[index].link == NULL)
            {
                main_node *new_main = calloc(1, sizeof(main_node));
                sub_node  *new_sub  = calloc(1, sizeof(sub_node));

                strcpy(new_main->word, word); // Store word
                new_main->file_count = 1;     // Appears in one file
                new_main->main_link  = NULL;  // No next word yet

                strcpy(new_sub->filename, temp->str);  // Store filename
                new_sub->word_count = 1;               // Word appears once in file
                new_sub->link = NULL;                  // No next sub-node

                new_main->sub_link = new_sub;          // Link sub_node to main_node
                arr[index].link = new_main;           // Store main_node in hash table
            }
            else  // ---------------------------
                  // CASE 2: Slot already has words, check if word exists
                  // ---------------------------
            {
                main_node *m_ptr = arr[index].link;
                int found_word = 0;  // Flag if word exists

                while (m_ptr != NULL)
                {
                    if (strcmp(m_ptr->word, word) == 0)  // Word found in hash table
                    {
                        found_word = 1;

                        sub_node *s_ptr = m_ptr->sub_link;
                        int found_file = 0;  // Flag if file already recorded for this word

                        while (s_ptr != NULL)
                        {
                            if (strcmp(s_ptr->filename, temp->str) == 0)
                            {
                                s_ptr->word_count++;  // Increment count if word repeats in same file
                                found_file = 1;
                                break;
                            }
                            s_ptr = s_ptr->link;
                        }

                        if (!found_file)  // Word exists but file not recorded
                        {
                            sub_node *new_sub = calloc(1, sizeof(sub_node));
                            strcpy(new_sub->filename, temp->str);
                            new_sub->word_count = 1;

                            new_sub->link = m_ptr->sub_link; // Insert at start of sub_node list
                            m_ptr->sub_link = new_sub;
                            m_ptr->file_count++;  // Increment number of files containing this word
                        }
                        break;  // Stop searching for this word
                    }
                    m_ptr = m_ptr->main_link;  // Move to next main_node
                }

                if (!found_word)  // Word does not exist in hash table
                {
                    main_node *new_main = calloc(1, sizeof(main_node));
                    sub_node  *new_sub  = calloc(1, sizeof(sub_node));

                    strcpy(new_main->word, word);
                    new_main->file_count = 1;

                    strcpy(new_sub->filename, temp->str);
                    new_sub->word_count = 1;

                    new_main->sub_link  = new_sub;
                    new_main->main_link = arr[index].link; // Insert at start of main_node list
                    arr[index].link     = new_main;        // Update hash table pointer
                }
            }
        }

        fclose(fp);        // Close current file
        temp = temp->link; // Move to next file
    }
}
