#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define HIGH_SCORE_PATH ".high_scores"
typedef struct {
  int score;
  char name[100];

} HighScoreEntry; // get_high_scores() {}

int add_high_scores(HighScoreEntry *high_score_entry) {
  char buffer[250];

  int fd = open(HIGH_SCORE_PATH, O_WRONLY | O_APPEND | O_CREAT, 0644);
  if (fd == -1) {
    perror("Unable to add high score");
    return -1;
  }
  int len = snprintf(buffer, sizeof(buffer), "%s %d %s", high_score_entry->name,
                     high_score_entry->score, ctime(&(time_t){time(NULL)}));

  if (len < 0) {
    perror("snprintf failed");
    close(fd);
    return -1;
  }

  if (write(fd, buffer, (size_t)len) == -1) {
    perror("write failed");
    close(fd);
    return -1;
  }

  close(fd);
  return 1;
}

int main() {
  char *name = "Sean May";
  int points = 2355423;

  HighScoreEntry entry = {.score = points, .name = "Billy Bob"};
  add_high_scores(&entry);
}
