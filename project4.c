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
   struct list_node_s* prev_p;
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

//TODO: Complete me
   //initiates struct list node
   struct list_node_s* temp_p;

   //allocates mem in the heap
   temp_p = (struct list_node_s*) malloc(sizeof(struct list_node_s));

   //checks that the memory allocated in the heap is not NULL
   if (temp_p == NULL) {
      return NULL;
   }

   //allocate a spot in the heap for data
   temp_p->data = malloc(size * sizeof(char));

   //if null free up the memory
   if (temp_p->data == NULL) {
      free(temp_p);
      return NULL;
   }

   //setting the values of the prev and next
   temp_p->prev_p = NULL;
   temp_p->next_p = NULL;


   //returning the new node pointer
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

//TODO: Complete me

   int status = Member(list_p, string);

   if (status) {
      printf("Element is already in the list!\n");
      return;
   }

   struct list_node_s* new_node_p = Allocate_node(strlen(string) + 1);
   if (new_node_p == NULL) {
      return;
   }

   strcpy(new_node_p->data, string);

   struct list_node_s* curr_p = list_p->h_p;
   while (curr_p != NULL) {

      if (strcmp(curr_p->data, new_node_p->data) >= 0) {
         break;
      }

      curr_p = curr_p->next_p;

   }

   //Empty List
   if (list_p->h_p == NULL) {
      list_p->h_p = new_node_p;
      list_p->t_p = new_node_p;
   }

   //insert in the head
   else if (curr_p == list_p->h_p) {
      new_node_p->next_p = curr_p;
      curr_p->prev_p = new_node_p;
      list_p->h_p = new_node_p;
   }

   //insert at tail
   else if (curr_p == NULL) {
      new_node_p->prev_p = list_p->t_p;
      list_p->t_p->next_p = new_node_p;
      list_p->t_p = new_node_p;
   }

   //insert in middle
   else {
      new_node_p->next_p = curr_p;
      new_node_p->prev_p = curr_p->prev_p;

      curr_p->prev_p->next_p = new_node_p;
      curr_p->prev_p = new_node_p;


   }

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

//TODO: Complete me
   //initiates struct list node
   struct list_node_s* curr_p = list_p->h_p;

   //checks that memory allocated in the heap is not null
   while (curr_p != NULL) {
      //calls for comparison calculation
      int compare = strcmp(string, curr_p->data);

      //if equal return 1
      if (compare == 0) {
         return 1;

      }

      //if less than return 0
      if (compare < 0) {
         return 0;
      }

      //iterate through next
      curr_p = curr_p->next_p;
   }
   return 0;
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

//TODO: Complete me
   //initialize pointer to head of list
   struct list_node_s* curr_p = list_p->h_p;

   //iterates through list to find string
   while (curr_p != NULL) {

      //calls a compare into val to compare string with the current data
      int compare = strcmp(string, curr_p->data);

      //if string is found
      if (compare == 0) {
         break;

      }

      //if string comes before current node
      if (compare < 0) {
         break;
      }

      //moves to next node in the list
      curr_p = curr_p->next_p;
   }

   //checks if the string is not in the list
   if (curr_p == NULL || strcmp(string, curr_p->data) != 0) {
      printf("%s is not in the list\n", string);
      return;

   }

   //checking if the node being deleted is thew head
   if (curr_p->prev_p == NULL) {
      list_p->h_p = curr_p->next_p;

   }

   else {
      curr_p->prev_p->next_p = curr_p->next_p;

   }

   //checking if node being deleted is the tail
   if (curr_p->next_p == NULL) {
      list_p->t_p = curr_p->prev_p;
   }

   else {
      curr_p->next_p->prev_p = curr_p->prev_p;
   }
   //frees up memory for data
   free(curr_p->data);

   //frees up memory allocated for curr
   free(curr_p);

}  /* Delete */

/*-----------------------------------------------------------------*/
/* Function:   Free_list
 * Purpose:    Free storage used by list
 * In/out arg: list_p = pointers to head and tail of list
 */
void Free_list(struct list_s* list_p) {

   //initiates the pointer to the head of list
   struct list_node_s* curr_p = list_p->h_p;

   //iterates through the list
   while (curr_p != NULL) {


      //saves the pointer to the next node
      struct list_node_s* next_p = curr_p->next_p;

      //frees memory allocated for the nodes data
      free(curr_p->data);

      //frees memory allocated for the node itself
      free(curr_p);

      //moves to the next node in the list
      curr_p = next_p;


   }

   //sets the head and tail pointers to null
   list_p->h_p = NULL;
   list_p->t_p = NULL;

//TODO: Complete me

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

