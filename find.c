#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

// Function to check if  'needle' is a substring of 'haystack'
int contains(const char *haystack, const char *needle)
{
  for (int i = 0; haystack[i]; i++)
  {
      int j = 0;
      while (needle[j] && haystack[i + j] && haystack[i + j] == needle[j])
      {
          j++;
      }
       if  (needle[j] == '\0')
       {
          return 1;
       }
  }
  return 0;
}

// Function to get file name from a path
char* get_filename(char *path)
{
  static char *p;
  for(p = path + strlen(path); p >= path && *p != '/'; p--);
  p++;
  return p;
}

// Recursive function to search for files
void find(char *path, const char *filename)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if ((fd = open(path, 0)) < 0)
  {
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  if (fstat(fd, &st) < 0)
  {
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  if (st.type != T_DIR)
  {
    close(fd);
    if (contains(path, filename))
    {
        printf("%s\n", path);
    }
    return;
  }

  if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf)
  {
    printf("find: path too long\n");
    close(fd);
    return;
  }
  
  strcpy(buf, path);
  p = buf + strlen(buf);
  *p++ = '/';

  while(read(fd, &de, sizeof(de)) == sizeof(de))
  {
    if (de.inum == 0)
      continue;
    
    if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
      continue;

    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = 0;

    if (stat(buf, &st) < 0)
    {
      printf("find: cannot stat %s\n", buf);
      continue;
    }

    switch (st.type)
    {
    case T_FILE:
      if (contains(de.name, filename))
      {
        printf("%s\n", buf);
      }
      break;

    case T_DIR:
      find(buf, filename);
      break;
    }
  }
  
  close(fd);
}

int main(int argc, char *argv[])
{
  if (argc != 3)
  {
    fprintf(2, "Usage: find <directory> <filename>\n");
    exit(1);
  }

  find(argv[1], argv[2]);
  exit(0);
}