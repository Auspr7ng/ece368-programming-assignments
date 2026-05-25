#include <stdio.h>
#include <stdlib.h>
#include "shell_list.h"
#include "sequence.h"

// Helper function to free the linked list
static void free_list(Node *head) {
    Node *current = head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
}

//perform bubble sort on a single linked list with gap = 1 by relinking the nodes instead of swapping values
static Node* bubble_sort_for_gap_1(Node *head, long *n_comp) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    int swapped = 1;

    while(swapped){
        swapped = 0;//reset swapped flag for each pass
        Node temp;
        temp.next = head; // Create a dummy node to simplify edge cases
        Node *prev = &temp;
        Node *current = head;

        while(current != NULL && current->next != NULL) {
            (*n_comp)++; // Increase the comparison count for each comparison made
            if (current->value > current->next->value) {
                // Swap the nodes by relinking them
                Node *next = current->next;

                current->next = next->next; // Link current to the node after next
                next->next = current; // Link next to current
                prev->next = next; // Link prev to next

                swapped = 1; //swap occurred

                prev = next; // Move prev to the new position after the swap
                current = prev->next; // Move current to the next node after the swap
            }
            else{
                //No swap made, just move the pointers
                prev = current;
                current = current->next;
            }
        }
        head = temp.next; // Update head after each pass
    }

    return head; // Return the sorted list
}

//helper function to get n to generate 2p3q sequence
static int get_n(Node *head){
    int n = 0;
    while(head != NULL) {
        n++;
        head = head->next;
    }
    return n;
}

static Node* bubble_sort(Node *head, int k, long *n_comp, int n){
    if(head == NULL || head->next == NULL) {
        return head;
    }
    if(k <= 0 || k >= n) {
        return head; // Invalid gap, return the original list
    }

    int swapped = 1;
    //keep looping until no swaps are made
    while(swapped){
        swapped = 0; //reset swapped flag for each pass
        Node temp;
        temp.next = head; // Create a dummy node to simplify edge cases
        Node *prev = &temp; //node before node1
        Node *node1 = head; //node at postion i
        Node *prev2 = prev; //node before node2
        Node *node2 = head; //node at position i+k

        //move node2 to the k-th position(i + k)
        for(int step = 0; step < k; step++){
            prev2 = node2;
            node2 = node2->next;
        }

        //slides the i+k window across the list until node2 reaches the end
        while(node2 != NULL){
            (*n_comp)++; // Increase the comparison count for each comparison made
            if(node1->value > node2->value){
                Node *next_node2 = node2->next; // Store the next node for node2
                Node *next_node1 = node1->next; // Store the next node for node1
                Node *moved_right = node1; // Store the node that will be moved to the right after the swap

                if(prev2 == node1){
                    //adjacent case: k = 1
                    prev->next = node2;
                    node1->next = next_node2;
                    node2->next = node1;
                    swapped = 1; //swap occurred
                    //move the window forward
                    prev = node2; // Move prev to the new position after the swap
                    node1 = node1->next; // Move node1 to the next position
                    prev2 = node1; // Move prev2 to the new position after the swap
                    node2 = (node1 ? node1->next : NULL); // Move node2 to the next position
                }
                else{
                    //non-adjacent case: k > 1
                    prev->next = node2;
                    prev2->next = node1;
                    node2->next = next_node1;
                    node1->next = next_node2;
                    swapped = 1; //swap occurred
                    //move the window forward
                    prev = node2; // Move prev to the new position after the swap
                    node1 = next_node1; // Move node1 to the next position
                    prev2 = moved_right; // move prev2 to the right after the swap
                    node2 = next_node2; // Move node2 to the next position
                }
            }else{
                //no swap case
                prev = node1;
                node1 = node1->next;
                prev2 = node2;
                node2 = node2->next;
            }
        }
        head = temp.next; // Update head after each pass
    }
    return head; //sorted list
}

Node *List_Load_From_File(char *filename, int *status){
    if(status == NULL) {
        return NULL;
    }

    FILE *fptr = fopen(filename, "rb");
    if (fptr == NULL) {
        *status = -1; // File opening failed
        return NULL;
    }
    
    // Initialize the linked list pointers
    Node *head = NULL;
    Node *tail = NULL;

    long value;
    //read one long value at a time from the file and create a new node for each value
    while (fread(&value, sizeof(long), 1, fptr) == 1) {
        Node *new_node = (Node *)malloc(sizeof(Node)); //exactly one malloc at a time
        if (new_node == NULL) {
            fclose(fptr);
            free_list(head); // Free the list before returning
            *status = -1;
            return NULL;
        }
        new_node->value = value;
        new_node->next = NULL;

        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } 
        else {
            tail->next = new_node;
            tail = new_node;
        }
    }
    fclose(fptr);
    *status = 0; // Successfully loaded
    return head; //return can be NULL if the file is empty or has no valid data
}

int List_Save_To_File(char *filename, Node *list){
    FILE *fptr = fopen(filename, "wb");
    if (fptr == NULL) {
        return -1; // Failed to open file for writing
    }

    int count = 0;
    Node *current = list;

    while (current != NULL) {
        if (fwrite(&current->value, sizeof(long), 1, fptr) != 1) {
            fclose(fptr);
            return -1; // failed to write to file
        }
        count++;
        current = current->next;
    }
    fclose(fptr);
    return count; //return number of elements written
}

Node *List_Shellsort(Node *list, long *n_comp){
    //reset the n_comp count
    if(n_comp != NULL) {
        *n_comp = 0;
    }
    //error checking & special cases: empty list or single element list -> already sorted
    if(list == NULL || list->next == NULL){
        return list;
    }
    //get the list length n for generating 2p3q sequence
    int n = get_n(list);

    //generate the 2p3q sequence
    int sequence_size = 0;
    long *gap_sequence = Generate_2p3q_Seq(n, &sequence_size);
    if(gap_sequence == NULL) {
        Node *fail_to_generate = bubble_sort_for_gap_1(list, n_comp); // Failed to generate gap sequence
        return fail_to_generate;
    }
    //shell sort
    for (int i = sequence_size - 1; i >= 0; i--) {
        int k = (int)gap_sequence[i]; 
        if (k == 1) {
            list = bubble_sort_for_gap_1(list, n_comp); //use the bubble sort for gap = 1 case
        } 
        else {
            list = bubble_sort(list, k, n_comp, n);
        }
    }
    free(gap_sequence); // Free the gap sequence array after use
    return list; // Return the sorted list
}
