#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define DEVICE_PATH "/dev/lab4.2_dao_quang_duong"
#define BUF_SIZE 1024

int main()
{
  int fd;
  char write_buf[] = "Xin chao tu user-space!";
  char read_buf[BUF_SIZE];

  // Mở file thiết bị
  fd = open(DEVICE_PATH, O_RDWR);
  if (fd < 0)
  {
    perror("Không thể mở thiết bị");
    return 1;
  }
  printf("Thiết bị mở thành công: %s\n", DEVICE_PATH);

  // Ghi dữ liệu xuống thiết bị
  ssize_t written = write(fd, write_buf, strlen(write_buf));
  if (written < 0)
  {
    perror("Lỗi khi ghi dữ liệu");
    close(fd);
    return 1;
  }
  printf("Đã ghi '%s' (%ld byte)\n", write_buf, written);

  // Đọc dữ liệu từ thiết bị
  ssize_t read_bytes = read(fd, read_buf, BUF_SIZE - 1);
  if (read_bytes < 0)
  {
    perror("Lỗi khi đọc dữ liệu");
    close(fd);
    return 1;
  }

  read_buf[read_bytes] = '\0'; // Đảm bảo chuỗi kết thúc null
  printf("Đã đọc từ thiết bị: '%s'\n", read_buf);

  // Đóng thiết bị
  close(fd);
  printf("Đã đóng thiết bị.\n");

  return 0;
}
