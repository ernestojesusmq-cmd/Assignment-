// call_to_action.h - structure declarations and file reading for Calls to Action

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX_CALLS 100
#define MAX_CATEGORY 50
#define MAX_DESC 512
#define LINE_LENGTH 600
#define MAX_FILENAME 100

struct CallToAction {
	int number;
	char category[MAX_CATEGORY];
	char description[MAX_DESC];
};

// Reads call_to_action.txt into the struct array and returns total count (-1 on error)
int readCallsFile(struct CallToAction calls[]) {
	FILE* fp = fopen("call_to_action.txt", "r");
	char line[LINE_LENGTH];
	int count = 0;

	if (fp == NULL) {
		printf("Error opening call_to_action.txt\n");
		return -1;
	}

	while (count < MAX_CALLS && fgets(line, sizeof(line), fp) != NULL) {
		if (sscanf_s(line, "%d|%[^|]|%[^\n]",
			&calls[count].number,
			calls[count].category, MAX_CATEGORY,
			calls[count].description, MAX_DESC) == 3) {
			count++;
		}
	}

	fclose(fp);
	return count;
}
