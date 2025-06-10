#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define DEVICE1 "/dev/lab5.1_duong"
#define DEVICE2 "/dev/lab5.2_duong"

// Hàm in một dòng cụ thể từ buffer
void print_line(const char *buffer, const char *prefix)
{
  char *line = strstr(buffer, prefix);
  if (line)
  {
    char *end = strchr(line, '\n');
    if (end)
    {
      char temp[256];
      strncpy(temp, line, end - line);
      temp[end - line] = '\0';
      printf("%s\n", temp);
    }
    else
    {
      printf("%s\n", line);
    }
  }
  else
  {
    printf("Khong tim thay du lieu: %s\n", prefix);
  }
}

int main(void)
{
  int fd1 = -1, fd2 = -1;
  int choice;
  char write_buffer[BUFFER_SIZE];
  char read_buffer[BUFFER_SIZE];
  ssize_t bytes_written, bytes_read;

  while (1)
  {
    printf("\nMenu chuc nang:\n");
    printf("1. Open thiet bi lab5.1_duong\n");
    printf("2. Nhap so he 10 va ghi ra thiet bi lab5.1_duong\n");
    printf("3. Doc so he 2 tu lab5.1_duong\n");
    printf("4. Doc so he 8 tu lab5.1_duong\n");
    printf("5. Doc so he 16 tu lab5.1_duong\n");
    printf("6. Dong thiet bi lab5.1_duong\n");
    printf("7. Lay thoi gian tuyet doi (micro giay) tu lab5.2_duong\n");
    printf("8. Lay thoi gian tuyet doi (nano giay) tu lab5.2_duong\n");
    printf("9. Lay thoi gian tuong doi tu lab5.2_duong\n");
    printf("10. Dong thiet bi lab52_minh va ket thuc chuong trinh\n");
    printf("Chon: ");
    scanf("%d", &choice);
    getchar(); // Xoa ky tu newline

    switch (choice)
    {
    case 1:
      if (fd1 >= 0)
      {
        printf("Thiet bi lab5.1_duong da duoc mo!\n");
      }
      else
      {
        fd1 = open(DEVICE1, O_RDWR);
        if (fd1 < 0)
        {
          fprintf(stderr, "Khong mo duoc %s: %s\n", DEVICE1, strerror(errno));
        }
        else
        {
          printf("Mo thiet bi %s thanh cong\n", DEVICE1);
        }
      }
      break;

    case 2:
      if (fd1 < 0)
      {
        printf("Hay mo thiet bi lab5.1_duong truoc!\n");
        break;
      }
      printf("Nhap so he 10: ");
      if (fgets(write_buffer, BUFFER_SIZE, stdin) == NULL)
      {
        fprintf(stderr, "Loi khi nhap du lieu\n");
        break;
      }
      write_buffer[strcspn(write_buffer, "\n")] = '\0';
      bytes_written = write(fd1, write_buffer, strlen(write_buffer));
      if (bytes_written < 0)
      {
        fprintf(stderr, "Loi khi ghi vao %s: %s\n", DEVICE1, strerror(errno));
      }
      else
      {
        printf("Ghi %zd bytes vao %s: %s\n", bytes_written, DEVICE1, write_buffer);
      }
      break;

    case 3:
    case 4:
    case 5:
      if (fd1 < 0)
      {
        printf("Hay mo thiet bi lab5.1_duong truoc!\n");
        break;
      }
      lseek(fd1, 0, SEEK_SET);
      bytes_read = read(fd1, read_buffer, BUFFER_SIZE - 1);
      if (bytes_read < 0)
      {
        fprintf(stderr, "Loi khi doc tu %s: %s\n", DEVICE1, strerror(errno));
        break;
      }
      read_buffer[bytes_read] = '\0';
      if (choice == 3)
      {
        print_line(read_buffer, "Binary: ");
      }
      else if (choice == 4)
      {
        print_line(read_buffer, "Octal: ");
      }
      else
      {
        print_line(read_buffer, "Hex: ");
      }
      break;

    case 6:
      if (fd1 >= 0)
      {
        close(fd1);
        fd1 = -1;
        printf("Dong thiet bi %s thanh cong\n", DEVICE1);
      }
      else
      {
        printf("Thiet bi lab5.1_duong chua duoc mo!\n");
      }
      break;

    case 7:
    case 8:
    case 9:
      if (fd2 < 0)
      {
        fd2 = open(DEVICE2, O_RDWR);
        if (fd2 < 0)
        {
          fprintf(stderr, "Khong mo duoc %s: %s\n", DEVICE2, strerror(errno));
          break;
        }
        else
        {
          printf("Mo thiet bi %s thanh cong\n", DEVICE2);
        }
      }
      lseek(fd2, 0, SEEK_SET);
      bytes_read = read(fd2, read_buffer, BUFFER_SIZE - 1);
      if (bytes_read < 0)
      {
        fprintf(stderr, "Loi khi doc tu %s: %s\n", DEVICE2, strerror(errno));
        break;
      }
      read_buffer[bytes_read] = '\0';
      if (choice == 7)
      {
        print_line(read_buffer, "Absolute time (us): ");
      }
      else if (choice == 8)
      {
        print_line(read_buffer, "Absolute time (ns): ");
      }
      else
      {
        print_line(read_buffer, "Relative time (jiffies): ");
      }
      break;

    case 10:
      if (fd1 >= 0)
      {
        close(fd1);
        printf("Dong thiet bi %s thanh cong\n", DEVICE1);
      }
      if (fd2 >= 0)
      {
        close(fd2);
        printf("Dong thiet bi %s thanh cong\n", DEVICE2);
      }
      printf("Ket thuc chuong trinh\n");
      return 0;

    default:
      printf("Lua chon khong hop le!\n");
      break;
    }
  }

  return 0;
}
