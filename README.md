# Calculator
A calculator program I made in a class at Oregon State University, programmed in C. All citations for externally used code are present inside prog5.c. Any AI tools were used only as guides for implementing specific C operations as allowed by the Fall 2026 CS274 Artificial Intelligence Chatbot policy:

>You ARE allowed to use AI chatbots for small snippets of code, as you would by using online reference like Reddit or a language-specific website that helps engineers understand how to implement certain tasks in different programming languages.

No AI code was directly copied/pasted into the program, and any code inspired by AI generated solutions was modified for use by this program and its functionality verified by me.

## Compiling and running the program
Download the file prog5.c. To run, open a terminal window and compile the program using gcc with the following syntax:

`gcc -o [filename] [prog5.c location]`

where _filename_ is the name you give the compiled program and _prog5.c location_ is where prog5.c is stored.
For example, if you want to name the compiled program _calc_ and the prog5.c file is stored in your downloads folder, which is usually a subfolder of your home directory, you would type:

`gcc -o calc ~/Downloads/prog5.c`

The compiled program will be called _calc_ and saved into the same directory as prog5.c using this syntax.

This program features a first-in-first-out five-level stack that it uses to store integers (longs), floating points (doubles), and strings. The stack is implemented as a singly linked list, and it will be displayed to the user after an operation is performed. Items get inserted and removed from the stack at level 1. Once the stack is filled and another item is added to the stack, the item at the top (level 5) will be deleted to make room for the next addition.

To run the program, type the complete filepath to the compiled program, or if you are already in the directory where it is stored, just type its filename (the name you gave it when compiling) and press enter. You will be presented with a `#` prompt. Refer to the list of supported operations below.

## Operations

This calculator uses postfix or Reverse Polish Notation for its operations. You will need to add the appropriate number of items to the stack before any operations can be performed.

**Adding an item to the stack:** Type either an integer, double, or string and press enter. The value will be added to the stack as long as it is valid, and the stack will be displayed after the operation is complete. If an invalid input is entered, the program will display "Bad Input" and will not add the item.

>A valid integer is a signed value from the most negative value to the most positive value a C _long_ data type can hold, with no decimal points. A valid double is a signed value from the most negative value to the most positive value a C _double_ data type can hold, with exactly one decimal point. A valid string is a sequence of 1 to 32 characters, and can contain all lowercase letters, all 10 digits (0-9), and whitespace. To add a negative integer or double, put a `-` sign before the number.

**Removing an item from the stack:** Type `d` at the `#` prompt and press enter. The item at level 1 will be removed, and every item in the stack will be lowered by one level. The updated stack will then be displayed. If the stack is already empty, you will receive the error "Insufficient Arguments" and the operation will not be performed.

**Addition:** Type `+` at the `#` prompt and press enter. At least two levels in the stack need to be filled to perform an addition. Levels 1 and 2 will be added together, the items in levels 1 and 2 will be dropped from the stack, and the result of the addition will be added to the stack at level 1. The updated stack will then be displayed. If at least one of the operands is a string, the result will be a concatenated string with level 2's item on the left, and level 1's item on the right. If the stack is empty or only one level is filled, you will receive the error "Insufficient Arguments" and the operation will not be performed.

**Subtraction:** Type `-` at the `#` prompt and press enter. At least two levels in the stack need to contain either an integer or double to perform a subtraction. The number at level 1 will be subtracted from the number at level 2, the items in levels 1 and 2 will be dropped from the stack, and the result of the subtraction will be added to the stack at level 1. The updated stack will then be displayed. If a string is present in either or both items in levels 1 and 2, you will receive the error "Bad Arguments" and the operation will not be performed. If the stack is empty or only one level is filled, you will receive the error "Insufficient Arguments" and the operation will not be performed.

**Multiplication:** Type `*` at the `#` prompt and press enter. At least two levels in the stack need to contain either an integer or double to perform a multiplication. The numbers at levels 1 and 2 will be multiplied, the items in levels 1 and 2 will be dropped from the stack, and the result of the multiplication will be added to the stack at level 1. The updated stack will then be displayed. If a string is present in either or both items in levels 1 and 2, you will receive the error "Bad Arguments" and the operation will not be performed. If the stack is empty or only one level is filled, you will receive the error "Insufficient Arguments" and the operation will not be performed.

**Division:** Type `/` at the `#` prompt and press enter. At least two levels in the stack need to contain either an integer or double to perform a division. The number at level 2 will be divided by the number in level 1, the items in levels 1 and 2 will be dropped from the stack, and the result of the division will be added to the stack at level 1. The updated stack will then be displayed. If a string is present in either or both items in levels 1 and 2, you will receive the error "Bad Arguments" and the operation will not be performed. If the stack is empty or only one level is filled, you will receive the error "Insufficient Arguments" and the operation will not be performed.

**Roll:** Type `r` at the `#` prompt and press enter. This will move the highest item on the stack to level 1, and every item in the stack will move up one level. For example, if the stack is currently
```
3: 5.6
2: badger
1: 69420
```

Then performing a roll will result in

```
3: badger
2: 69420
1: 5.6
```

If there is only one item on the stack, performing a roll will have no effect. If the stack is empty, you will receive the error "Insufficient Arguments" and the operation will not be performed.

**Quit:** Type `q` at the `#` prompt and press enter. The program will exit and you will be returned to the environment from which the program was called.
