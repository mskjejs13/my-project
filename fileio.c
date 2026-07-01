/**
 * fileio.c — 二进制文件读写、链表释放
 */

#include "student.h"
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(dir) _mkdir(dir)
#else
#include <unistd.h>
#define MKDIR(dir) mkdir(dir, 0755)
#endif

extern int data_modified;

int count_students(StudentNode *head) {
    int count = 0;
    StudentNode *cur = head;
    while (cur) { count++; cur = cur->next; }
    return count;
}

int load_students(StudentNode **head) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        /* 文件不存在属于正常情况 */
        return 0;
    }

    Student temp;
    int loaded = 0;
    while (fread(&temp, sizeof(Student), 1, fp) == 1) {
        StudentNode *node = (StudentNode *)malloc(sizeof(StudentNode));
        if (!node) {
            printf("错误: 内存不足! 仅加载了 %d 条记录。\n", loaded);
            fclose(fp);
            return loaded;
        }
        node->data = temp;
        node->next = *head;
        *head = node;
        loaded++;
    }

    fclose(fp);
    printf("已从 %s 加载 %d 条学生记录。\n", DATA_FILE, loaded);
    return loaded;
}

int save_students(StudentNode *head) {
    /* 确保 data 目录存在 */
    struct stat st;
    if (stat(DATA_DIR, &st) != 0) {
        if (MKDIR(DATA_DIR) != 0) {
            printf("错误: 无法创建 %s 目录!\n", DATA_DIR);
            return 0;
        }
        printf("已创建 %s 目录。\n", DATA_DIR);
    }

    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        printf("错误: 无法打开文件 %s 进行写入!\n", DATA_FILE);
        return 0;
    }

    StudentNode *cur = head;
    int saved = 0;
    while (cur) {
        if (fwrite(&cur->data, sizeof(Student), 1, fp) != 1) {
            printf("错误: 写入文件失败!\n");
            fclose(fp);
            return saved;
        }
        saved++;
        cur = cur->next;
    }

    fclose(fp);
    data_modified = 0;
    printf("已保存 %d 条学生记录到 %s。\n", saved, DATA_FILE);
    return saved;
}

void free_list(StudentNode *head) {
    StudentNode *cur = head;
    while (cur) {
        StudentNode *next = cur->next;
        free(cur);
        cur = next;
    }
}
