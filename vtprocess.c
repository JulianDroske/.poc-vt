#include "stdio.h"
#include "time.h"

#include "unistd.h"
#include "fcntl.h"

#include "sys/ioctl.h"
#include "linux/vt.h"

void zzz(long int ms) {
	struct timespec s = { ms / 1000L, (ms % 1000L) * 1000000L };
	nanosleep(&s, NULL);
}

int main(void) {
	int fd = open("/dev/tty0", O_RDWR | O_CLOEXEC);
	if (fd < 0) { perror("open"); return 1; }

	struct vt_mode mode = { .mode = VT_PROCESS };
	if (ioctl(fd, VT_SETMODE, &mode)) { perror("ioctl_vt_setmode(VT_PROCESS)"); return 1; }
	zzz(10 * 1000);
	mode.mode = 0;
	if (ioctl(fd, VT_SETMODE, &mode)) { perror("ioctl_vt_setmode(0)"); return 1; }

	close(fd);
	return 0;
}
