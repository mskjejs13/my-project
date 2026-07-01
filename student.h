/**
 * student.h — 学生成绩管理系统 数据结构与函数声明
 * C99, 仅依赖标准库
 */

#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ========== 常量 ========== */
#define COURSE_COUNT    3
#define MAX_ID_LEN      16
#define MAX_NAME_LEN    24
#define MAX_GENDER_LEN  8
#define MAX_CLASS_LEN   24
#define DATA_DIR        "data"
#define DATA_FILE       "data/students.dat"

/* 课程名称 */
extern const char *COURSE_NAMES[COURSE_COUNT];

/* ========== 数据结构 ========== */
typedef struct {
    char  id[MAX_ID_LEN];
    char  name[MAX_NAME_LEN];
    char  gender[MAX_GENDER_LEN];
    char  class_name[MAX_CLASS_LEN];
    float scores[COURSE_COUNT];   /* -1 表示缺考 */
    float total;
    float avg;
} Student;

typedef struct StudentNode {
    Student          data;
    struct StudentNode *next;
} StudentNode;

/* ========== display.c ========== */
void print_main_menu(void);
void print_student_header(void);
void print_student_row(const Student *s);
void print_separator(int width);
void print_sub_menu(const char *title);
void wait_enter(void);
void clear_input_buffer(void);

/* ========== student.c ========== */
StudentNode *find_student(StudentNode *head, const char *id);
int  add_student(StudentNode **head);
int  modify_student(StudentNode *head);
int  delete_student(StudentNode **head);
void query_student(StudentNode *head, const char *id);
void manage_students(StudentNode **head);

/* ========== score.c ========== */
float read_score(const char *course_name);
void  enter_scores(StudentNode *head);
void  modify_scores(StudentNode *head);
void  query_scores(StudentNode *head);
void  manage_scores(StudentNode *head);

/* ========== stats.c ========== */
void  calc_student(Student *s);
void  calc_all(StudentNode *head);
void  show_course_stats(StudentNode *head);
void  sort_students(StudentNode *head, int by_course);   /* by_course: -1=总分, 0/1/2=单科 */
void  show_all_students(StudentNode *head);
void  manage_stats(StudentNode *head);

/* ========== fileio.c ========== */
int  load_students(StudentNode **head);
int  save_students(StudentNode *head);
void free_list(StudentNode *head);
int  count_students(StudentNode *head);

#endif /* STUDENT_H */
