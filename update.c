#include "inverted_search.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

/* ------------------- SLL Helpers ------------------- */

/* Delete a specific file from the linked list */
int delete_element(Slist **head, char *filename)
{
    if (*head == NULL)  // If list is empty
    {
        return FAILURE;
    }

    Slist *temp = *head;
    Slist *prev = NULL;

    while (temp != NULL)
    {
        if (strcmp(temp->str, filename) == 0)  // Match found
        {
            if (prev == NULL)  // If the node to delete is the head
            {
                *head = temp->link;
            }
            else  // Node is in middle or end
            {
                prev->link = temp->link;
            }
            free(temp);  // Free memory
            return SUCCESS;
        }
        prev = temp;
        temp = temp->link;
    }
    return FAILURE;  // File not found
}

/* Clear the entire linked list */
void clear_file_list(Slist **head)
{
    Slist *temp;
    while (*head)
    {
        temp = *head;
        *head = (*head)->link;
        free(temp);
    }
}

/* ------------------- Update Database ------------------- */

int update_database(hash_node arr[], Slist **head)
{
    char filename[100];
    printf("Enter the database file (.txt):\n");
    scanf("%s", filename);

    /* Check for valid .txt extension */
    if (strstr(filename, ".txt") == NULL)
    {
        printf("Error: Enter a valid .txt file\n");
        return FAILURE;
    }

    FILE *fp = fopen(filename, "r");
    if (fp == NULL)  // File not found or cannot open
    {
        printf("DATABASE file not found or empty\n");
        return FAILURE;
    }

    char word[50];   // Temporary buffer for words
    int index, filecount;

    /* Quick check for valid database markers (# at start and end) */
    char word1 = getc(fp);
    fseek(fp, -2, SEEK_END);
    char word2 = getc(fp);

    if (word1 != '#' || word2 != '#')
    {
        printf("Entered file is NOT a valid DATABASE file\n");
        fclose(fp);
        return FAILURE;
    }

    fseek(fp, 0, SEEK_SET);  // Reset file pointer to beginning

    /* Clear old file list to prepare for new files */
    clear_file_list(head);

    char last_file[100] = "";   // To remember only the last file name

    /* Read each word entry from the database file */
    while (fscanf(fp, "#%d;%[^;];%d;", &index, word, &filecount) == 3)
    {
        for (int i = 0; i < filecount; i++)
        {
            char file_name[100];
            int word_count;

            /* Read file name and word count, stop if invalid format */
            if (fscanf(fp, "%[^;];%d;", file_name, &word_count) != 2 || file_name[0] == '#')
                break;

            /* Track the last file encountered */
            if (strlen(last_file) == 0 || strcmp(file_name, last_file) > 0)
            {
                strcpy(last_file, file_name);
            }

            /* ------------------ Hash Table Update ------------------ */
            main_node *main_temp = arr[index].link;
            main_node *found = NULL;

            /* Search if word already exists in hash table */
            while (main_temp)
            {
                if (strcmp(main_temp->word, word) == 0)
                {
                    found = main_temp;
                    break;
                }
                main_temp = main_temp->main_link;
            }

            if (found == NULL)  // Word not found, create new main_node
            {
                main_node *new_main = malloc(sizeof(main_node));
                strcpy(new_main->word, word);
                new_main->file_count = 1;
                new_main->sub_link = NULL;
                new_main->main_link = arr[index].link;
                arr[index].link = new_main;
                found = new_main;
            }
            else  // Word found, increment file count
            {
                found->file_count++;
            }

            /* Add sub_node for this file under the word */
            sub_node *new_sub = malloc(sizeof(sub_node));
            strcpy(new_sub->filename, file_name);
            new_sub->word_count = word_count;
            new_sub->link = found->sub_link;
            found->sub_link = new_sub;
        }

        /* Skip remaining characters until end of line */
        int ch;
        while ((ch = fgetc(fp)) != '\n' && ch != EOF);
    }

    fclose(fp);

    /* ------------------ Keep Only Last File ------------------ */
    clear_file_list(head);  // Clear old list
    if (strlen(last_file) > 0)
    {
        insert_at_last(head, last_file);  // Insert only the last file
    }

    printf("INFO : Database is updated successfully\n");
    print_list(*head);  // Show updated file list
    return SUCCESS;
}
