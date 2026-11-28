/* CS 274 Program 5 by Max Riley, 11/22/26

  This is a calculator that can add, subtract,
  multiply, and divide two integers or floats,
  as well as concatenate strings. User will
  provide input and operators in postfix
  notation.

  Citations for the following code/functions:
  Date: 11/22/26
  Based on CS274 Canvas section 5-8
  Source URL: https://canvas.oregonstate.edu/courses/2061096/assignments/10670591?module_item_id=27217639
  Based on CS274 Canvas section 5-5
  Source URL: https://canvas.oregonstate.edu/courses/2061096/pages/5-5-file-i-slash-o?module_item_id=27217636

  Citations for use of AI tools (small code snippets):
  Date: 11/22/26
  Prompt: How do I check long and double overflow in C?
  Prompt: How to concatenate strings in C
  Prompt: In main, if the user enters a single long, double, or string, it should just get pushed back to the
          stack. My assignType function assigns input a type. How do I push it to the stack from main?
          (Attached picture of assignType function)
  Source: OpenAI. (November 2026). ChatGPT [Large language model]. https://chatgpt.com.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

// Modified from Canvas section 5-8
struct Level
{
    int type; // 0 means long, 1 means double, 2 means string
    long longvalue;
    double doublevalue;
    char* stringvalue;
    struct Level* next;
} typedef Level;

// Modified from Canvas section 5-8
Level* push(Level* head, int in_type, long in_long, double in_double, char* in_string)
{
    // Create space, this will be the new head
    Level* newLevel = (Level*)malloc(sizeof(Level));
    
    // Set the data and link the new level to the current head
    newLevel->type = in_type;
    newLevel->longvalue = in_long;
    newLevel->doublevalue = in_double;
    if (in_type == 2)
    {
      newLevel->stringvalue = malloc(strlen(in_string) + 1);
      strcpy(newLevel->stringvalue, in_string);
    }
    else
    {
      newLevel->stringvalue = NULL;
    }
    
    // This new head points to the old head; the old head is now node 2
    newLevel->next = head;
    
    // traversing stack to check for overflow and removing top node if necessary
    Level* current = newLevel;
    int currLevel = 1;
    while (current->next != NULL && currLevel < 5)
    {
      current = current->next;
      currLevel++;
    }
    if (current->next != NULL)
    {
      free(current->next->stringvalue);
      free(current->next);
      current->next = NULL;
    }

    // Return the new head, this is the only way to get the new head address
    return newLevel;
}

// Pop item from the stack
Level* pop(Level* head, FILE* logFile)
{
  // check if stack is empty
  if (head == NULL)
  {
    printf("Insufficient Arguments\n");
    fprintf(logFile, "Insufficient Arguments\n");
    return NULL;
  }

  // setting head->next as the new head
  Level* temp = head;
  head = head->next;
  free(temp->stringvalue);
  free(temp);
  return(head);
}

// Prints the contents of the stack using recursion
void printStack(Level* head, int level, FILE* logFile)
{
  // check if stack is empty
  if (head == NULL && level == 1)
  {
    printf("Empty Stack\n");
    fprintf(logFile, "Empty Stack\n");
    return;
  }

  // base case: head is null and stack is NOT empty
  if (head == NULL)
  {
    return;
  }
  
  // recursive case: move until final node reached
  printStack(head->next, level + 1, logFile);

  printf("%d: ", level);
  fprintf(logFile, "%d: ", level);

  // print node contents based on type
  if (head->type == 0)
  {
    printf("%ld\n", head->longvalue);
    fprintf(logFile, "%ld\n", head->longvalue);
  }
  else if (head->type == 1)
  {
    printf("%g\n", head->doublevalue);
    fprintf(logFile, "%g\n", head->doublevalue);
  }
  else if (head->type == 2)
  {
    printf("%s\n", head->stringvalue);
    fprintf(logFile, "%s\n", head->stringvalue);
  }
}

// moves the highest level in stack to first level if stack size >= 2
Level* roll(Level* head, FILE* logFile)
{
  // print error on empty stack
  if (head == NULL)
  {
    printf("Insufficient Arguments\n");
    fprintf(logFile, "Insufficient Arguments\n");
  }

  // if stack size is at least 2, rearrange nodes
  else if (head->next != NULL)
  {
    Level* current = head;
    while(current->next->next != NULL)
    {
      current = current->next;
    }
    Level* temp = current->next;
    current->next = NULL;
    temp->next = head;
    return temp;
  }
  return head;
}

// function to add integers and doubles and concatenate strings
Level* add(Level*head, FILE* logFile)
{
  // check if stack is empty or only one level
  if (head == NULL || head->next == NULL)
  {
    printf("Insufficient Arguments\n");
    fprintf(logFile, "Insufficient Arguments\n");
  }
  // checking for longs in both levels 1 and 2
  else if (head->type == 0 && head->next->type == 0)
  {
    long a = head->longvalue;
    long b = head->next->longvalue;
    long result = a + b;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 0, result, 0.0, NULL);
  }
  
  // checking for doubles in both levels 1 and 2
  else if (head->type == 1 && head->next->type == 1)
  {
    double a = head->doublevalue;
    double b = head->next->doublevalue;
    double result = a + b;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 1, 0, result, NULL);
  }

  // checking for a double and a long in levels 1 and 2
  else if ((head->type == 0 && head->next->type == 1) ||
           (head->type == 1 && head->next->type == 0))
  {
    double a;
    double b;

    // if level 1 is a long, level 2 must be a double
    if (head->type == 0)
    {
      a = head->longvalue;
      b = head->next->doublevalue;
    }
    // if level 1 is a double, level 2 must be a long
    else
    {
      a = head->doublevalue;
      b = head->next->longvalue;
    }
    double result = a + b;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 1, 0, result, NULL);
  }

  // checking for string in either level 1 or 2
  else if (head->type == 2 || head->next->type == 2)
  {
    char num1[64];
    char num2[64];

    char* str1;
    char* str2;

    // if level 1 is a long, convert to string
    if (head->type == 0)
    {
      snprintf(num1, sizeof(num1), "%ld", head->longvalue);
      str1 = num1;
    }
    // if level 1 is a double, convert to string
    else if (head->type == 1)
    {
      snprintf(num1, sizeof(num1), "%.17g", head->doublevalue);
      str1 = num1;
    }
    else
    {
      str1 = head->stringvalue;
    }

    // if level 2 is a long, convert to string
    if (head->next->type == 0)
    {
      snprintf(num2, sizeof(num2), "%ld", head->next->longvalue);
      str2 = num2;
    }
    // if level 2 is a double, convert to string
    else if (head->next->type == 1)
    {
      snprintf(num2, sizeof(num2), "%.17g", head->next->doublevalue);
      str2 = num2;
    }
    else
    {
      str2 = head->next->stringvalue;
    }

    // Allocate enough space for both strings
    char* result = malloc(strlen(str2) + strlen(str1) + 1);

    // Concatenate level 2 followed by level 1
    strcpy(result, str2);
    strcat(result, str1);

    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 2, 0, 0.0, result);
    free(result);
  }
  return head;
}

// Function to subtract two integers/doubles or one and the other
Level* subtract(Level* head, FILE* logFile)
{
  // check if stack is empty or only one level
  if (head == NULL || head->next == NULL)
  {
    printf("Insufficient Arguments\n");
    fprintf(logFile, "Insufficient Arguments\n");
  }  

  // check if levels 1 or 2 are strings
  else if (head->type == 2 || head->next->type == 2)
  {
    printf("Bad Arguments\n");
    fprintf(logFile, "Bad Arguments\n");
  }
  // checking for longs in both levels 1 and 2
  else if (head->type == 0 && head->next->type == 0)
  {     
    long a = head->longvalue;
    long b = head->next->longvalue;
    long result = b - a;
    head = pop(head, logFile);  
    head = pop(head, logFile);
    head = push(head, 0, result, 0.0, NULL);
  }
    
  // checking for doubles in both levels 1 and 2
  else if (head->type == 1 && head->next->type == 1)
  {
    double a = head->doublevalue;
    double b = head->next->doublevalue;
    double result = b - a;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 1, 0, result, NULL);
  }
  // checking for a double and a long in levels 1 and 2
  else if ((head->type == 0 && head->next->type == 1) ||
           (head->type == 1 && head->next->type == 0))
  {
    double a;
    double b;

    // if level 1 is a long, level 2 must be a double
    if (head->type == 0)
    {
      a = head->longvalue;
      b = head->next->doublevalue;
    }
    // if level 1 is a double, level 2 must be a long   
    else
    {
      a = head->doublevalue;
      b = head->next->longvalue;
    }
    double result = b - a;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 1, 0, result, NULL);
  }  
  return head; 
}

// Function to multiply two integers/doubles or one and the other
Level* multiply(Level* head, FILE* logFile)
{
  // check if stack is empty or only one level
  if (head == NULL || head->next == NULL)
  {
    printf("Insufficient Arguments\n");
    fprintf(logFile, "Insufficient Arguments\n");
  }
           
  // check if levels 1 or 2 are strings
  else if (head->type == 2 || head->next->type == 2)
  {
    printf("Bad Arguments\n");
    fprintf(logFile, "Bad Arguments\n");
  }
  // checking for longs in both levels 1 and 2
  else if (head->type == 0 && head->next->type == 0)
  {
    long a = head->longvalue;
    long b = head->next->longvalue;
    long result = a * b;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 0, result, 0.0, NULL);
  }
// checking for doubles in both levels 1 and 2
  else if (head->type == 1 && head->next->type == 1)
  {
    double a = head->doublevalue;
    double b = head->next->doublevalue;
    double result = a * b;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 1, 0, result, NULL);
  }
  // checking for a double and a long in levels 1 and 2
  else if ((head->type == 0 && head->next->type == 1) ||
           (head->type == 1 && head->next->type == 0))
  {
    double a;
    double b;

    // if level 1 is a long, level 2 must be a double
    if (head->type == 0)
    {
      a = head->longvalue;
      b = head->next->doublevalue;
    }
    // if level 1 is a double, level 2 must be a long
    else
    {
      a = head->doublevalue;
      b = head->next->longvalue;
    }
    double result = a * b;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 1, 0, result, NULL);
  }
  return head;
}

// Function to divide two integers/doubles or one and the other
Level* divide(Level*head, FILE* logFile)
{
  // check if stack is empty or only one level
  if (head == NULL || head->next == NULL)
  {
    printf("Insufficient Arguments\n");
    fprintf(logFile, "Insufficient Arguments\n");
  }
           
  // check if levels 1 or 2 are strings
  else if (head->type == 2 || head->next->type == 2)
  {
    printf("Bad Arguments\n");
    fprintf(logFile, "Bad Arguments\n");
  }
  // checking for longs in both levels 1 and 2
  else if (head->type == 0 && head->next->type == 0)
  {
    long a = head->longvalue;
    long b = head->next->longvalue;
    
    // checking for divide by 0
    if (a == 0)
    {
      printf("Cannot divide by 0\n");   
      fprintf(logFile, "Cannot divide by 0\n");
      return head;
    }
    long result = b / a;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 0, result, 0.0, NULL);
  }
// checking for doubles in both levels 1 and 2
  else if (head->type == 1 && head->next->type == 1)
  {
    double a = head->doublevalue;
    double b = head->next->doublevalue;
    
    // checking for divide by 0
    if (a == 0)
    {
      printf("Cannot divide by 0\n");
      fprintf(logFile, "Cannot divide by 0\n");
      return head;
    }
    double result = b / a;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 1, 0, result, NULL);
  }
  // checking for a double and a long in levels 1 and 2
  else if ((head->type == 0 && head->next->type == 1) ||
           (head->type == 1 && head->next->type == 0))
  {
    double a;
    double b;

    // if level 1 is a long, level 2 must be a double
    if (head->type == 0)
    {
      a = head->longvalue;
      b = head->next->doublevalue;
    }
    // if level 1 is a double, level 2 must be a long
    else
    {
      a = head->doublevalue;
      b = head->next->longvalue;
    }

    // checking for divide by 0
    if (a == 0)
    {
      printf("Cannot divide by 0\n");
      fprintf(logFile, "Cannot divide by 0\n");
      return head;
    }
    double result = b / a;
    head = pop(head, logFile);
    head = pop(head, logFile);
    head = push(head, 1, 0, result, NULL);
  }
  return head;
}

/* Checks user input and either returns its type
(long (0), double(1), string(2)) or -1 for an
invalid input. Should only be run AFTER input is
determined to not be a single operator.
*/ 
int assignType(char* input)
{
  // by default, type is set to 0
  int type = 0;

  int digitPresent = 0;
  int dcmlPresent = 0;
  for (int i = 0; input[i] != '\0'; i++)
  {
    // marking if a digit is present (useful for after loop)
    if (input[i] >= '0' && input[i] <= '9' && digitPresent == 0)
    {
      digitPresent++;
    }

    /* Checking for presence of decimal point,
    if present once, set to type 1.  If
    present more than once or if already ID'd
    as a string, the input is invalid.
    */
    if (input[i] == '.')
    {
      if (dcmlPresent > 0 || type == 2)
      {
        return -1;
      }
      else if (dcmlPresent == 0)
      {
        dcmlPresent++;
        type = 1;
      }
    }
    
    // checking for invalid characters
    else if ((input[i] == '-' && i != 0) || 
            ((input[i] < 'a' || input[i] > 'z') &&
            (input[i] < '0' || input[i] > '9') &&
            isspace((unsigned char)input[i]) == 0  && input[i] != '-'))
    {
      return -1;
    }

    /* checking for valid string characters and
    preemptively marking as type 2 if found
    */
    else if ((input[i] >= 'a' && input[i] <= 'z') || isspace((unsigned char)input[i]))
    {
      /* If we're inside this else if, the input cannot be a long or
      double. If the first char is a '-' in this case, input is invalid.
      */
      if (input[0] == '-' || type == 1)
      {
        return -1;
      }
      type = 2;
    }
  }
  // edge case check: long or double but no digits present
  if (type != 2 && digitPresent == 0)
  {
    return -1;
  }

  // checking string length
  if (type == 2 && strlen(input) > 32)
  {
    return -1;
  }

  // checking if long/double exceeds C lower/upper limits
  char* end;
  errno = 0;
  if (type == 0)
  {
    strtol(input, &end, 10);
    if (errno == ERANGE)
    {
        return -1;
    }
  }
  else if (type == 1)
  {
    double value = strtod(input, &end);
    if (errno == ERANGE && (value == HUGE_VAL || value == -HUGE_VAL))
    {
        return -1;
    }
  }
  // if we got this far, the input is valid and type is identified
  return type;
}

int main()
{
  Level* head = NULL;
  
  // open file
  FILE* fileStream;
  fileStream = fopen("prog5_log.txt", "w+");

  while (1)
  {
    printf("# ");
    fprintf(fileStream, "# ");

    // getting user input, saving it into temporary array
    char input[400];
    fgets(input, sizeof(input), stdin);
    fprintf(fileStream, "%s", input);

    // removing newline from input
    char* newline = strstr(input, "\n");
    if (newline != NULL) {
      *newline = '\0';
    }

    // calling appropriate function based on user input
    if (strlen(input) == 1 && input[0] == 'd')
    {
      head = pop(head, fileStream);
    }
    else if (strlen(input) == 1 && input[0] == 'r')
    {
      head = roll(head, fileStream);
    }
    else if (strlen(input) == 1 && input[0] == 'q')
    {
      // delete stack and close files before exiting
      while (head != NULL)
      {
        head = pop(head, fileStream);
      }
      fclose(fileStream);
      exit(0);
    }
    else if (strlen(input) == 1 && input[0] == '+')
    {
      head = add(head, fileStream);
    }
    else if (strlen(input) == 1 && input[0] == '-')
    {
      head = subtract(head, fileStream);
    }
    else if (strlen(input) == 1 && input[0] == '*')
    {
      head = multiply(head, fileStream);
    }
    else if (strlen(input) == 1 && input[0] == '/')
    {
      head = divide(head, fileStream);
    }
    else
    {
      /* User must have entered a long, double, or string.
      Assign the input a type and convert it to that type,
      then push it to the stack.
      */
      int inputType = assignType(input);
      if (inputType == -1)
      {
        printf("Bad Input\n");
        fprintf(fileStream, "Bad Input\n");
      }
      else if (inputType == 0)
      {
        long value = strtol(input, NULL, 10);
        head = push(head, 0, value, 0.0, NULL);
      }
      else if (inputType == 1)
      {
        double value = strtod(input, NULL);
        head = push(head, 1, 0, value, NULL);
      }
      else  // inputType == 2
      {
        head = push(head, 2, 0, 0.0, input);
      }
    }
    printStack(head, 1, fileStream);
  }
}
