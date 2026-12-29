#ifndef HST_COMPAT_IO_H
#define HST_COMPAT_IO_H
/* MinGW declares filelength with another result type. */
#define filelength(handle) HstFileLength(handle)
int HstFileLength(int handle);
#endif
