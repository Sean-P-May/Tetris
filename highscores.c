#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define HIGH_SCORE_PATH ".high_scores"
typedef struct {
  int score;
  char name[100];
  time_t timestamp;

} HighScoreEntry; // get_hig

HighScoreEntry high_scores[25];

void get_high_scroes() {
  char buffer[256];
  int fd = open(HIGH_SCORE_PATH, O_RDONLY | O_CREAT);
  int bytes_read;

  while (read(fd, buffer, 256) > 0) {
    printf("%s", buffer);
  }
}

int record_high_score(HighScoreEntry *high_score_entry) {
  char buffer[256];

  int fd = open(HIGH_SCORE_PATH, O_WRONLY | O_APPEND | O_CREAT, 0644);
  if (fd == -1) {
    perror("Unable to add high score");
    return -1;
  }
  int len =
      snprintf(buffer, sizeof(buffer), "%s | %d | %ld\n",
               high_score_entry->name, high_score_entry->score, high_score_entry->timestamp;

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
  //  HighScoreEntry e1 = {.name = "Billy SadeBoi", .score = 92345};
  //  HighScoreEntry e2 = {.name = "Grundle Guzzler", .score = 12345};
  //  HighScoreEntry e3 = {.name = "Scene Mae", .score = 52345};

  //  record_high_score(&e1);
  //  record_high_score(&e2);
  //  record_high_score(&e3);
}
