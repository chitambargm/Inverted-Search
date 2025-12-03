#include "inverted_search.h"

/* ------------------- Save Database to File ------------------- */
void save_database(hash_node arr[])
{
    char file[100];  // Buffer to store filename for saving
    printf("Enter the filename to save database (.txt): ");
    scanf("%s", file);

    // ---------------------------
    // Check if user entered a .txt file
    // ---------------------------
    if (strstr(file, ".txt"))  
    {
        FILE *fp = fopen(file, "w");  // Open file in write mode
        if (fp == NULL)               // Check if file opened successfully
        {
            printf("Error: file could not be opened\n");
            return;
        }

        // ---------------------------
        // Loop through all hash table indexes
        // ---------------------------
        for (int i = 0; i < 28; i++)
        {  
            if (arr[i].link != NULL)  // If hash bucket is not empty
            {
                main_node *savemain_temp = arr[i].link;  // Start at first main_node

                // Traverse all main_nodes (words) in this bucket
                while (savemain_temp != NULL)
                {
                    // Save word info: index, word, file count
                    fprintf(fp, "#%d;%s;%d;", i, savemain_temp->word, savemain_temp->file_count);

                    // Traverse the sub_node list (files containing this word)
                    sub_node *savesub_temp = savemain_temp->sub_link;
                    while (savesub_temp != NULL)
                    {
                        // Save filename and word count
                        fprintf(fp, "%s;%d;", savesub_temp->filename, savesub_temp->word_count);
                        savesub_temp = savesub_temp->link;  // Move to next sub_node
                    }

                    fprintf(fp, "#");     // End of this main_node entry
                    fprintf(fp, "\n");    // New line for next word

                    savemain_temp = savemain_temp->main_link;  // Move to next main_node
                }
            }
        }

        fclose(fp);  // Close file
        printf("%s saved successfully into the database\n", file);
    }
    else  // Invalid filename
    {
        printf("Invalid filename. Please enter a .txt file.\n");
    }
}
