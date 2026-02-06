#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <libgen.h>

//только для аски

void reverse(char *s) {
    size_t len = strlen(s);
    for (size_t i = 0; i < len/2; i++) {
        char tmp = s[i];
        s[i] = s[len-1-i];
        s[len-1-i] = tmp;
    }
}

long read_file(const char *path, char *buf) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    fread(buf, 1, size, f);
    fclose(f);
    buf[size] = '\0';
    return size;
}

int main(int argc, char *argv[]) {
    if (argc > 1) return 1;
    char src[PATH_MAX];
    realpath(argv[1], src);
    struct stat st;
    stat(src, &st);  // sys stat(2) → inode metadata
    if (!S_ISDIR(st.st_mode)) return 1;
    
    char parent[PATH_MAX], base[NAME_MAX+1];
    strcpy(parent, src);
    dirname(parent);//  /tmp/foo  - > /tmp
                        //  /tmp/foo/ - > /tmp/foo
    strcpy(base, basename(src));// /tmp/foo - >foo
    reverse(base);
    char dst[PATH_MAX];
    strcpy(dst, parent); // "/tmp"
    strcat(dst, "/");
    strcat(dst, base); // "/tmp/oof"
    mkdir(dst, 0700); // rwx-------
    DIR *d = opendir(src);
    struct dirent *e;
    char path[PATH_MAX], newpath[PATH_MAX];
    char *data = NULL;
    long cap = 0;   // текущая ёмкость data
    while ((e = readdir(d))) { //getdents64
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        strcpy(path, src);
        strcat(path, "/");
        strcat(path, e->d_name); // /abs/path/<entry>
        stat(path, &st);
        if (!S_ISREG(st.st_mode)) continue;// игнорируем каталоги fifo сокеты  symlink
        char name[NAME_MAX+1];
        char *ext = strrchr(e->d_name, '.'); // ищем последнюю точку
        if (ext) {                           // имя с расширением
             size_t n = ext - e->d_name;      // длина root части
             strncpy(name, e->d_name, n);     
              name[n] = '\0';                  
         } else {
             strcpy(name, e->d_name);         
         }
        reverse(name);                       
        if (ext) strcat(name, ext);         

        long size = st.st_size;
        if (cap < size + 1) {// +1 для '\0'
            data = realloc(data, size + 1);
            cap = size + 1;
        }
        long nread = read_file(path, data);
        reverse(data);  
        strcpy(newpath, dst);// "/tmp/oof"
        strcat(newpath, "/");
        strcat(newpath, name); // "/tmp/oof/elif.txt"
        FILE *f = fopen(newpath, "wb");
        fwrite(data, 1, nread, f);
        fclose(f);
    }
    closedir(d);
    free(data);
    return 0;
}
