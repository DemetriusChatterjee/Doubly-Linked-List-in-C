/* doubly_linked_list.c
 *
 * Implement a sorted linked list of strings with operations Insert 
 * in alphabetical order, Print, Member, Delete, Free_list.
 * The list nodes are doubly linked.
 * 
 * Input:    Single character lower case letters to indicate operations, 
 *           possibly followed by value needed by operation -- e.g. 'i'
 *           followed by "hello" to insert the string "hello" -- no 
 *           double or single quotes.
 *
 * Output:   Results of operations.
 *
 * Compile:  gcc -g -Wall -o doubly_linked_list doubly_linked_list.c
 *           
 * Run:      ./doubly_linked_list
 *
 */

/* You may not add any new header file */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Max 99 chars + '\0' */
#define STRING_MAX 100

struct list_node_s {
   char*  data;
   struct list_node_s* pred_p;
   struct list_node_s* next_p;
};

/* Pointers to the head and tail of the list */
struct list_s {
   struct list_node_s* h_p;
   struct list_node_s* t_p;
};

void Insert(struct list_s* list_p, char string[]);
void Print(struct list_s* list_p);
int  Member(struct list_s* list_p, char string[]);
void Delete(struct list_s* list_p, char string[]);
void Free_list(struct list_s* list_p);
char Get_command(void);
void Get_string(char string[]);
void Free_node(struct list_node_s* node_p);
struct list_node_s* Allocate_node(int size);
void Print_node(char title[], struct list_node_s* node_p);


/*-----------------------------------------------------------------*/
int main(void) {
   char          command;
   char          string[STRING_MAX];
   struct list_s list;  

   list.h_p = list.t_p = NULL;
      /* start with empty list */

   command = Get_command();
   while (command != 'q' && command != 'Q') {
      switch (command) {
         case 'i': 
         case 'I': 
            Get_string(string);
            Insert(&list, string);
            break;
         case 'p':
         case 'P':
            Print(&list);
            break;
         case 'm': 
         case 'M':
            Get_string(string);
            if (Member(&list, string))
               printf("%s is in the list\n", string);
            else
               printf("%s is not in the list\n", string);
            break;
         case 'd':
         case 'D':
            Get_string(string);
            Delete(&list, string);
            break;
         case 'f':
         case 'F':
            Free_list(&list);
            printf("List has been freed\n");
            break;
         default:
            printf("There is no %c command\n", command);
            printf("Please try again\n");
      }
      command = Get_command();
   }
   Free_list(&list);

   return 0;
}  /* main */


/*-----------------------------------------------------------------*/
/* Function:   Allocate_node
 * Purpose:    Allocate storage for a list node
 * Input arg:  size = number of chars needed in data member (including
 *                storage for the terminating null)
 * Return val: Pointer to the new node
 */
struct list_node_s* Allocate_node(int size) {
    struct list_node_s* temp_p;
   
    // Allocate memory for the node structure
    temp_p = (struct list_node_s*) malloc(sizeof(struct list_node_s));
    if (temp_p == NULL) return NULL;
    
    // Allocate memory for the string data
    temp_p->data = (char*) malloc(size * sizeof(char));
    if (temp_p->data == NULL) {
        free(temp_p);
        return NULL;
    }
    
    // Initialize pointers to NULL
    temp_p->pred_p = NULL;
    temp_p->next_p = NULL;
    
    return temp_p;
}  /* Allocate_node */


/*-----------------------------------------------------------------*/
/* Function:   Insert
 * Purpose:    Insert new node in correct alphabetical location in list
 * Input arg:  string = new string to be added to list
 * In/out arg: list_p = pointer to struct storing head and tail ptrs
 * Note:       If the string is already in the list, print a message
 *                and return, leaving list unchanged
 */
void Insert(struct list_s* list_p, char string[]) {
    // Check if string already exists
    if (Member(list_p, string)) {
        printf("%s is already in the list\n", string);
        return;
    }
    
    // Allocate new node
    struct list_node_s* new_node = Allocate_node(strlen(string) + 1);
    if (new_node == NULL) return;
    strcpy(new_node->data, string);
    
    // Empty list case
    if (list_p->h_p == NULL) {
        list_p->h_p = list_p->t_p = new_node;
        return;
    }
    
    // If string is less than head, insert at beginning
    if (strcmp(string, list_p->h_p->data) < 0) {
        new_node->next_p = list_p->h_p;
        list_p->h_p->pred_p = new_node;
        list_p->h_p = new_node;
        return;
    }
    
    // Find insertion point
    struct list_node_s* curr = list_p->h_p;
    while (curr->next_p != NULL && strcmp(string, curr->next_p->data) > 0) {
        curr = curr->next_p;
    }
    
    // Insert after curr
    new_node->next_p = curr->next_p;
    new_node->pred_p = curr;
    if (curr->next_p == NULL) {  // Inserting at tail
        list_p->t_p = new_node;
    } else {
        curr->next_p->pred_p = new_node;
    }
    curr->next_p = new_node;
}  /* Insert */

/*-----------------------------------------------------------------*/
/* Function:   Print
 * Purpose:    Print the contents of the nodes in the list
 * Input arg:  list_p = pointers to first and last nodes in list
 *
 * Hint: The implementation of this function (below) shows how
 * to traverse a linked list.
 */
void Print(struct list_s* list_p) {
   struct list_node_s* curr_p = list_p->h_p;

   printf("list = ");

   while (curr_p != NULL) {
      printf("%s ", curr_p->data);
      curr_p = curr_p->next_p;
   }
   printf("\n");
}  /* Print */


/*-----------------------------------------------------------------*/
/* Function:   Member
 * Purpose:    Search list for string
 * Input args: string = string to search for
 *             list_p = pointers to first and last nodes in list
 * Return val: 1, if string is in the list, 0 otherwise
 */
int  Member(struct list_s* list_p, char string[]) {
    struct list_node_s* curr = list_p->h_p;
    
    while (curr != NULL) {
        int cmp = strcmp(string, curr->data);
        if (cmp == 0) return 1;  // Found
        if (cmp < 0) return 0;   // Not found (passed insertion point)
        curr = curr->next_p;
    }
    
    return 0;  // Not found
}  /* Member */


/*-----------------------------------------------------------------*/
/* Function:   Free_node
 * Purpose:    Free storage used by a node of the list
 * In/out arg: node_p = pointer to node to be freed
 */
void Free_node(struct list_node_s* node_p) {
   free(node_p->data);
   free(node_p);
}  /* Free_node */


/*-----------------------------------------------------------------*/
/* Function:   Delete
 * Purpose:    Delete node containing string.
 * Input arg:  string = string to be deleted
 * In/out arg  list_p = pointers to head and tail of list
 * Note:       If the string is in the list, it will be unique.  So
 *             at most one node will be deleted.  If the string isn't
 *             in the list, the function just prints a message and
 *             returns, leaving the list unchanged.
 */
void Delete(struct list_s* list_p, char string[]) {
    if (list_p->h_p == NULL) {
        printf("%s is not in the list\n", string);
        return;
    }
    
    struct list_node_s* curr = list_p->h_p;
    
    while (curr != NULL) {
        int cmp = strcmp(string, curr->data);
        if (cmp == 0) {
            // Only node in list
            if (list_p->h_p == list_p->t_p) {
                list_p->h_p = list_p->t_p = NULL;
            }
            // Head node
            else if (curr == list_p->h_p) {
                list_p->h_p = curr->next_p;
                curr->next_p->pred_p = NULL;
            }
            // Tail node
            else if (curr == list_p->t_p) {
                curr->pred_p->next_p = NULL;
                list_p->t_p = curr->pred_p;
            }
            // Middle node
            else {
                curr->pred_p->next_p = curr->next_p;
                curr->next_p->pred_p = curr->pred_p;
            }
            Free_node(curr);
            return;
        }
        if (cmp < 0) {
            printf("%s is not in the list\n", string);
            return;  // Not found (passed insertion point)
        }
        curr = curr->next_p;
    }
    printf("%s is not in the list\n", string);
}  /* Delete */

/*-----------------------------------------------------------------*/
/* Function:   Free_list
 * Purpose:    Free storage used by list
 * In/out arg: list_p = pointers to head and tail of list
 */
void Free_list(struct list_s* list_p) {
    struct list_node_s* curr = list_p->h_p;
    
    while (curr != NULL) {
        struct list_node_s* temp = curr;
        curr = curr->next_p;
        Free_node(temp);
    }
    
    list_p->h_p = list_p->t_p = NULL;
}  /* Free_list */


/*-----------------------------------------------------------------*/
/* Function:   Get_command
 * Purpose:    Find and return the next non-whitespace character in
 *             the input stream
 * Return val: The next non-whitespace character in stdin
 */
char Get_command(void) {
   char c;

   printf("Please enter a command (i, d, m, p, f, q):  ");
   /* Put the space before the %c so scanf will skip white space */
   scanf(" %c", &c);
   return c;
}  /* Get_command */

/*-----------------------------------------------------------------*/
/* Function:   Get_string
 * Purpose:    Read the next string in stdin (delimited by whitespace)
 * Out arg:    string = next string in stdin
 */
void Get_string(char string[]) {

   printf("Please enter a string:  ");
   scanf("%s", string);
}  /* Get_string */


/*-----------------------------------------------------------------*/
/* Function:  Print_node
 * Purpose:   Print the data member in a node or NULL if the
 *            pointer is NULL
 * In args:   title:  name of the node
 *            node_p:  pointer to node
 */
void Print_node(char title[], struct list_node_s* node_p) {
   printf("%s = ", title);
   if (node_p != NULL)
      printf("%s\n", node_p->data);
   else
      printf("NULL\n");
}  /* Print_node */

