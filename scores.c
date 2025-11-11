#include "scores.h"
#include <stdio.h>
#include <stdlib.h>

#define SCORE_FILE "scores.txt"

// Helper function to read score and time from file
static void read_scores(int *best_score, int *best_time)
{
    FILE *fp = fopen(SCORE_FILE, "r");
    if (!fp)
    {
        *best_score = 0;
        *best_time = 99999; // some large value
        return;
    }
    fscanf(fp, "%d %d", best_score, best_time);
    fclose(fp);
}

// Helper function to write score and time to file
static void write_scores(int best_score, int best_time)
{
    FILE *fp = fopen(SCORE_FILE, "w");
    if (!fp)
    {
        printf("Error writing to score file!\n");
        return;
    }
    fprintf(fp, "%d %d", best_score, best_time);
    fclose(fp);
}

// Update best score if current score is higher
void update_best_score(int current_score)
{
    int best_score, best_time;
    read_scores(&best_score, &best_time);
    if (current_score > best_score)
    {
        best_score = current_score;
        write_scores(best_score, best_time);
    }
}

// Get the best score
int get_best_score(void)
{
    int best_score, best_time;
    read_scores(&best_score, &best_time);
    return best_score;
}

// Update best time if current time is lower
void update_best_time(int current_time)
{
    int best_score, best_time;
    read_scores(&best_score, &best_time);
    if (current_time < best_time)
    {
        best_time = current_time;
        write_scores(best_score, best_time);
    }
}

// Get the best time
int get_best_time(void)
{
    int best_score, best_time;
    read_scores(&best_score, &best_time);
    return best_time;
}
