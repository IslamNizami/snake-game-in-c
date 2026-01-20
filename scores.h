#ifndef SCORES_H
#define SCORES_H

/* Load top scores into array */
void loadScores(int scores[], int* count);

/*Save top scores from array to file */
void saveScores(int scores[], int count);

/*Update scores with new Score*/
void updateScores(int newScore);

#endif

