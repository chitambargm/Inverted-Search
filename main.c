/* 
Name - Chitambar.G.M
Batch ID - 25008_020
description :- This data structure project implements an inverted index-based search system that allows users to manage multiple text files efficiently.
               It validates files, stores them in a linked list, and creates a hash table-based database where each word points to a list of 
               files containing it along with word frequencies.The system supports creating, displaying, searching, updating, and saving the 
               database, handling letters, digits, and punctuation separately, and ensures fast word lookup across all files while maintaining 
               proper memory management.
*/
#include "inverted_search.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------- SLL Functions ------------------- */

/* Print the list of valid files in the linked list */
void print_list(Slist *head)
{
    if (head == NULL)  // Check if the list is empty
    {
        printf("INFO : List is empty\n");
        return;
    }

    while (head)  // Traverse the list
    {
        printf("%s -> ", head->str);  // Print each filename
        head = head->link;            // Move to next node
    }
    printf("NULL\n");  // End of list
}

/* Check if a filename is already present in the linked list */
int is_duplicate(Slist *head, const char *filename)
{
    while (head)
    {
        if (strcmp(head->str, filename) == 0)  // Compare filenames
        {
            return 1;  // Duplicate found
        }
        head = head->link;
    }
    return 0;  // No duplicate
}

/* Insert a filename at the end of the linked list */
int insert_at_last(Slist **head, char *data)
{
    Slist *new_node = malloc(sizeof(Slist));  // Allocate memory for new node
    if (!new_node) return FAILURE;            // Return failure if malloc fails

    strcpy(new_node->str, data);  // Copy filename
    new_node->link = NULL;        // New node is last, so next is NULL

    if (*head == NULL)  // If list is empty, new node becomes head
    {
        *head = new_node;
        return SUCCESS;
    }

    Slist *temp = *head;
    while (temp->link)  // Traverse to last node
        temp = temp->link;

    temp->link = new_node;  // Append new node at the end
    return SUCCESS;
}

/* ------------------- Main ------------------- */
int main(int argc, char *argv[])
{
    Slist *head = NULL;  // Head of the linked list to store valid filenames

    // Check if any filenames were provided as command line arguments
    if (argc < 2)
    {
        printf("INFO : Insufficient arguments\n");
        printf("USAGE : ./a.out <file1.txt> <file2.txt> ...\n");
        return FAILURE;
    }

    /* Validate all files and build linked list */
    for (int i = 1; i < argc; i++)
    {
        char *filename = argv[i];
        int valid = 1;  // Assume file is valid initially

        /* Empty name check */
        if (strlen(filename) == 0)
        {
            printf("INFO : This file has no name\n");
            valid = 0;
        }

        /* Extension check (.txt) */
        else if (strstr(filename, ".txt") == NULL)
        {
            printf("INFO : %s -> This file does not have a .txt extension\n", filename);
            valid = 0;
        }

        /* File open + empty check using file size */
        if (valid)
        {
            FILE *fp = fopen(filename, "r");  // Try opening file in read mode
            if (!fp)
            {
                printf("INFO : %s -> This file cannot be opened\n", filename);
                valid = 0;
            }
            else
            {
                fseek(fp, 0, SEEK_END);   // Move to end of file
                long size = ftell(fp);    // Get file size
                if (size == 0)            // Check if file is empty
                {
                    printf("INFO : %s -> This file is empty\n", filename);
                    valid = 0;
                }
                fclose(fp);  // Close file
            }
        }

        /* Duplicate check */
        if (valid && is_duplicate(head, filename))
        {
            printf("INFO : %s -> This file is repeated, so it will not be stored\n", filename);
            valid = 0;
        }

        /* Insert only valid files into linked list */
        if (valid)
        {
            if (insert_at_last(&head, filename) == SUCCESS)
            {
                printf("INFO : Successfully inserted %s into file list\n", filename);
            }
        }
    }

    /* Check if any valid files exist */
    if (head == NULL)
    {
        printf("INFO : No valid files found. Exiting program.\n");
        return FAILURE;
    }
    else
    {
        printf("INFO : Valid files:\n");
        print_list(head);  // Display valid files
    }

    /* Initialize hash table */
    hash_node arr[28] = {0};  // Hash table of size 28 (A-Z, digits, punctuation)
    int flag = 0;             // 0 = create allowed, 1 = update allowed, -1 = create done

    /* Menu loop */
    while (1)
    {
        int choice;
        printf("\nSelect your choice among following operations:\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Save Database\n");
        printf("4. Search Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("Enter your choice : ");

        if (scanf("%d", &choice) != 1)  // Validate input
        {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice)
        {
            case 1:  // Create database
                if (flag == 0)
                {
                    create_database(head, arr);
                    printf("INFO : Successful creation of database\n");
                    flag = -1;
                }
                else if (flag == 1)  // If update allowed
                {
                    if (head != NULL)
                    {
                        create_database(head, arr);
                        printf("Creation of DATABASE for file: %s\n", head->str);
                        head = NULL;  // Reset head
                    }
                    else
                    {
                        printf("INFO : No new files to create database\n");
                    }
                }
                else
                {
                    printf("INFO : Database is already created\n");
                }
                break;

            case 2:  // Display database
                display_database(arr);
                break;

            case 3:  // Save database to file
                save_database(arr);
                break;

            case 4:  // Search database
                search_database(arr);
                break;

            case 5:  // Update database
                if (flag == 0)
                {
                    if (update_database(arr, &head) == SUCCESS)
                        flag = 1;
                }
                else if (flag == 1)
                {
                    printf("INFO : Update already done. Not allowed again.\n");
                }
                else
                {
                    printf("INFO : Update not allowed after database creation.\n");
                }
                break;

            case 6:  // Exit program
                printf("Exiting...\n");
                return SUCCESS;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return SUCCESS;
}
