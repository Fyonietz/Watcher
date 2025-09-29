#include <cstdlib>
#include <iostream>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/inotify.h>
#include <unistd.h>
#define EVENT_SIZE (sizeof(struct inotify_event))
#define EVENT_BUF_LEN (1024 * (EVENT_SIZE + 16))

void print_event(struct inotify_event *event) {
  if (event->mask & IN_CREATE) {
    std::cout << "File Created: " << event->name << std::endl;
  }

  if (event->mask & IN_DELETE) {
    std::cout << "File Deleted: " << event->name << std::endl;
  }

  if (event->mask & IN_MODIFY) {
    std::cout << "File Modified: " << event->name << std::endl;
  }
}

int main(int argc, char *argv[]) {
  std::cout << "Running..." << std::endl;
  std::string input = argv[1];
  if (argc > 1) {
    std::cout << input << std::endl;
  };
  int lenght, i = 0;
  int fd, wd;
  char buffer[EVENT_BUF_LEN];

  fd = inotify_init();
  if (fd == -1) {
    perror("inotify_init");
    exit(EXIT_FAILURE);
  }

  wd = inotify_add_watch(fd, input.c_str(), IN_CREATE | IN_DELETE | IN_MODIFY);
  if (wd == -1) {
    perror("inotify_add_watch");
    exit(EXIT_FAILURE);
  }

  while (1) {
    lenght = read(fd, buffer, EVENT_BUF_LEN);
    if (lenght == -1) {
      perror("Read");
      exit(EXIT_FAILURE);
    }
    while (i < lenght) {
      struct inotify_event *event = (struct inotify_event *)&buffer[i];
      print_event(event);
      i += EVENT_SIZE + event->len;
    }
    i = 0;
  }
  close(fd);
  return 0;
}
