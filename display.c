/**
 * display.c — 菜单显示、表格格式化输出
 */

#include "student.h"

const char *COURSE_NAMES[COURSE_COUNT] = {"C语言", "高等数学", "大学英语"};

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void wait_enter(void) {
    printf("\n按回车键返回主菜单...");
    clear_input_buffer();
}

void print_separator(int width) {
    for (int i = 0; i < width; i++) putchar('-');
    putchar('\n');
}

void print_main_menu(void) {
    printf("\n");
    printf("  ╔══════════════════════════════════════╗\n");
    printf("  ║       学 生 成 绩 管 理 系 统       ║\n");
    printf("  ╠══════════════════════════════════════╣\n");
    printf("  ║  1. 学生基本信息管理                ║\n");
    printf("  ║  2. 成绩录入与修改                  ║\n");
    printf("  ║  3. 成绩查询                        ║\n");
    printf("  ║  4. 成绩统计                        ║\n");
    printf("  ║  5. 成绩排序                        ║\n");
    printf("  ║  6. 数据保存                        ║\n");
    printf("  ║  0. 退出系统                        ║\n");
    printf("  ╚══════════════════════════════════════╝\n");
    printf("  请选择 (0-6): ");
}

void print_sub_menu(const char *title) {
    printf("\n");
    printf("  ┌──────────────────────────────────────┐\n");
    printf("  │  %-36s │\n", title);
    printf("  └──────────────────────────────────────┘\n");
}

void print_student_header(void) {
    printf("\n");
    print_separator(95);
    printf("%-14s %-12s %-6s %-14s", "学号", "姓名", "性别", "班级");
    for (int i = 0; i < COURSE_COUNT; i++)
        printf(" %-8s", COURSE_NAMES[i]);
    printf(" %-8s %-8s\n", "总分", "平均分");
    print_separator(95);
}

void print_student_row(const Student *s) {
    printf("%-14s %-12s %-6s %-14s",
           s->id, s->name, s->gender, s->class_name);
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (s->scores[i] < 0)
            printf(" %-8s", "缺考");
        else
            printf(" %-8.1f", s->scores[i]);
    }
    printf(" %-8.1f %-8.1f\n", s->total, s->avg);
}
