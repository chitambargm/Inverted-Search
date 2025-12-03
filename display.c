#include "inverted_search.h"
#include <string.h>
#include <stdlib.h>

/* ------------------- Compare function for qsort ------------------- */
/* Compares filenames of sub_node pointers alphabetically */
int compare_files(const void *a, const void *b)
{
    sub_node *s1 = *(sub_node **)a;
    sub_node *s2 = *(sub_node **)b;
    return strcmp(s1->filename, s2->filename);
}

/* ------------------- Display Database ------------------- */
void display_database(hash_node arr[])
{
    // Print table header
    printf("\n--------------------- DATABASE ---------------------\n");
    printf("%-7s %-15s %-12s %-15s %-10s\n",
           "Index", "Word", "Filecount", "Filename", "Wordcount");
    printf("---------------------------------------------------------------\n");

    // Traverse hash table buckets 0-27
    for (int i = 0; i < 28; i++)
    {
        main_node *m_node = arr[i].link;  // Pointer to main_node (word)

        while (m_node != NULL)  // Traverse all words in this bucket
        {
            // Collect all sub_nodes (files) into an array for sorting
            sub_node *subs[100];   // Assuming max 100 files per word
            int sub_count = 0;
            sub_node *s_node = m_node->sub_link;

            while (s_node)  // Traverse sub_node list
            {
                subs[sub_count++] = s_node;
                s_node = s_node->link;
            }

            // Sort sub_nodes alphabetically by filename
            qsort(subs, sub_count, sizeof(sub_node *), compare_files);

            // Print each file info for this word
            for (int j = 0; j < sub_count; j++)
            {
                if (j == 0)  // First file: print full row with word info
                {
                    printf("%-7d %-15s %-12d %-15s %-10d\n",
                           i, m_node->word, m_node->file_count,
                           subs[j]->filename, subs[j]->word_count);
                }
                else  // Other files: leave word/index empty for readability
                {
                    printf("%-7s %-15s %-12s %-15s %-10d\n",
                           "", "", "", subs[j]->filename, subs[j]->word_count);
                }
            }

            m_node = m_node->main_link; // Move to next word
        }
    }

    printf("---------------------------------------------------------------\n\n");
}
