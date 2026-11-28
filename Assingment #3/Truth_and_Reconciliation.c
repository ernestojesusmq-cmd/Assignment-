// Truth_and_Reconciliation.c - program to analyze and save Truth and Reconciliation Calls to Action

#include "call_to_action.h"

void utilClearInputBuffer(void);
char toLowerChar(char c);
int isSameCategory(char str1[], char str2[]);
void displayAvailableCategories(struct CallToAction calls[], int count);
void getValidCategoryInput(char input[], struct CallToAction calls[], int count);
void displayAllCalls(struct CallToAction calls[], int count);
void searchByCategory(struct CallToAction calls[], int count);
void saveByCategoryToFile(struct CallToAction calls[], int count);

int main(void) {
	struct CallToAction calls[MAX_CALLS] = { 0 };
	int totalCalls = 0;
	int choice = 0;

	// Call the function from call_to_action.h to read the text file
	totalCalls = readCallsFile(calls);

	if (totalCalls == -1) {
		return 1;
	}

	if (totalCalls == 0) {
		printf("No valid Calls to Action found in call_to_action.txt\n");
		return 1;
	}

	// Menu loop with full input validation
	do {
		printf("\n=== Truth and Reconciliation Calls to Action ===\n");
		printf("1. Display all Calls to Action\n");
		printf("2. Search Calls to Action by category\n");
		printf("3. Display total number of Calls to Action\n");
		printf("4. Save Calls to Action by category to a new file\n");
		printf("5. Exit\n");
		printf("Enter your choice (1-5): ");

		if (scanf_s("%d", &choice) != 1) {
			printf("Invalid input. Please enter a number between 1 and 5.\n");
			utilClearInputBuffer();
			choice = 0;
		}
		else {
			utilClearInputBuffer();

			switch (choice) {
			case 1:
				displayAllCalls(calls, totalCalls);
				break;
			case 2:
				searchByCategory(calls, totalCalls);
				break;
			case 3:
				printf("\nTotal number of Calls to Action: %d\n", totalCalls);
				break;
			case 4:
				saveByCategoryToFile(calls, totalCalls);
				break;
			case 5:
				printf("\nExiting program. Goodbye!\n");
				break;
			default:
				printf("\nInvalid option. Please choose a number from 1 to 5.\n");
				break;
			}
		}
	} while (choice != 5);

	return 0;
}

// Displays all unique categories found in the loaded file
void displayAvailableCategories(struct CallToAction calls[], int count) {
	printf("\nAvailable categories: ");
	int first = 1;

	for (int i = 0; i < count; ++i) {
		int alreadyPrinted = 0;

		// Check if this category appeared earlier in the array
		for (int j = 0; j < i; ++j) {
			if (isSameCategory(calls[i].category, calls[j].category) == 1) {
				alreadyPrinted = 1;
			}
		}

		if (alreadyPrinted == 0) {
			if (first == 0) {
				printf(", ");
			}
			printf("%s", calls[i].category);
			first = 0;
		}
	}
	printf("\n");
}

// Prompts and validates user category input (rejects empty/spaces-only input)
void getValidCategoryInput(char input[], struct CallToAction calls[], int count) {
	int valid = 0;

	displayAvailableCategories(calls, count);

	while (valid == 0) {
		input[0] = '\0';
		printf("Enter category: ");

		// If user presses Enter immediately without typing anything
		if (scanf_s("%[^\n]s", input, MAX_CATEGORY) != 1) {
			printf("Invalid input. Category cannot be empty.\n");
			utilClearInputBuffer();
		}
		else {
			utilClearInputBuffer();

			// Check that the input has at least one non-space character
			int hasLetters = 0;
			for (int i = 0; input[i] != '\0'; ++i) {
				if (input[i] != ' ' && input[i] != '\t') {
					hasLetters = 1;
				}
			}

			if (hasLetters == 0) {
				printf("Invalid input. Please enter a valid category name.\n");
			}
			else {
				valid = 1;
			}
		}
	}
}

// Option 1: Display all Calls to Action neatly formatted
void displayAllCalls(struct CallToAction calls[], int count) {
	printf("\n--- All Calls to Action ---\n");
	for (int i = 0; i < count; ++i) {
		printf("\nCall #%d [%s]\n", calls[i].number, calls[i].category);
		printf("%s\n", calls[i].description);
	}
}

// Option 2: Search Calls to Action by category (case-insensitive)
void searchByCategory(struct CallToAction calls[], int count) {
	char searchCat[MAX_CATEGORY];
	int found = 0;

	getValidCategoryInput(searchCat, calls, count);

	printf("\n--- Search Results for '%s' ---\n", searchCat);
	for (int i = 0; i < count; ++i) {
		if (isSameCategory(calls[i].category, searchCat) == 1) {
			printf("\nCall #%d [%s]\n", calls[i].number, calls[i].category);
			printf("%s\n", calls[i].description);
			found++;
		}
	}

	if (found == 0) {
		printf("No Calls to Action found for category '%s'.\n", searchCat);
	}
}

// Option 4: Save Calls to Action by category to a new file
void saveByCategoryToFile(struct CallToAction calls[], int count) {
	char searchCat[MAX_CATEGORY];
	char outFilename[MAX_FILENAME];
	char suffix[] = "_calls.txt";
	int found = 0;

	getValidCategoryInput(searchCat, calls, count);

	// First check if the category exists before creating a file
	for (int i = 0; i < count; ++i) {
		if (isSameCategory(calls[i].category, searchCat) == 1) {
			found++;
		}
	}

	if (found == 0) {
		printf("No Calls to Action found for '%s'. No file was created.\n", searchCat);
		return;
	}

	// Build filename in lowercase without <string.h> or <ctype.h>
	int j = 0;
	for (int i = 0; searchCat[i] != '\0' && j < MAX_FILENAME - 12; ++i) {
		if (searchCat[i] == ' ') {
			outFilename[j] = '_';
		}
		else {
			outFilename[j] = toLowerChar(searchCat[i]);
		}
		j++;
	}

	// Append "_calls.txt" manually using a simple loop
	for (int k = 0; suffix[k] != '\0'; ++k) {
		outFilename[j] = suffix[k];
		j++;
	}
	outFilename[j] = '\0';

	FILE* outFp = fopen(outFilename, "w");

	if (outFp == NULL) {
		printf("Error creating file %s\n", outFilename);
		return;
	}

	for (int i = 0; i < count; ++i) {
		if (isSameCategory(calls[i].category, searchCat) == 1) {
			fprintf(outFp, "%d|%s|%s\n", calls[i].number, calls[i].category, calls[i].description);
		}
	}

	fclose(outFp);
	printf("Saved %d Call(s) to Action to '%s'.\n", found, outFilename);
}

// Converts an uppercase letter ('A'-'Z') to lowercase ('a'-'z') without <ctype.h>
char toLowerChar(char c) {
	if (c >= 'A' && c <= 'Z') {
		return c + 32;
	}
	return c;
}

// Compare two strings ignoring uppercase/lowercase without <string.h>
int isSameCategory(char str1[], char str2[]) {
	int i = 0;
	while (str1[i] != '\0' && str2[i] != '\0') {
		if (toLowerChar(str1[i]) != toLowerChar(str2[i])) {
			return 0;
		}
		i++;
	}

	if (str1[i] == '\0' && str2[i] == '\0') {
		return 1;
	}
	return 0;
}

// Clear input buffer (exact function from InputBuffer.c)
void utilClearInputBuffer(void) {
	char c;
	do {
		c = getchar();
	} while (c != '\n');
}
