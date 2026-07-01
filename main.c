/**
 * main.c — 学生成绩管理系统 主程序入口
 *
 * 编译: gcc main.c student.c score.c stats.c fileio.c display.c -o student_grade.exe
 * 运行: student_grade.exe
 */

#include "student.h"

/* 全局标记：是否有未保存的修改 */
int data_modified = 0;

int main(void) {
    /* Windows 下设置 UTF-8 编码以支持中文显示 */
#ifdef _WIN32
    system("chcp 65001 > nul 2>&1");
#endif

    StudentNode *head = NULL;

    printf("\n");
    printf("  ╔══════════════════════════════════════╗\n");
    printf("  ║       学 生 成 绩 管 理 系 统       ║\n");
    printf("  ║       Student Grade Management      ║\n");
    printf("  ╚══════════════════════════════════════╝\n");

    /* 启动时自动加载数据 */
    load_students(&head);

    int running = 1;
    while (running) {
        print_main_menu();

        int choice;
        if (scanf("%d", &choice) != 1) {
            printf("无效输入，请输入数字 0-6!\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                manage_students(&head);
                break;

            case 2:
                if (!head) {
                    printf("\n当前无学生数据，请先新增学生。\n");
                    wait_enter();
                } else {
                    manage_scores(head);
                }
                break;

            case 3:
                if (!head) {
                    printf("\n当前无学生数据。\n");
                    wait_enter();
                } else {
                    query_scores(head);
                }
                break;

            case 4:
                if (!head) {
                    printf("\n当前无学生数据。\n");
                    wait_enter();
                } else {
                    manage_stats(head);
                }
                break;

            case 5:
                if (!head) {
                    printf("\n当前无学生数据。\n");
                    wait_enter();
                } else {
                    manage_stats(head);  /* 复用统计菜单中的排序功能 */
                }
                break;

            case 6:
                if (!head) {
                    printf("\n当前无数据可保存。\n");
                } else {
                    save_students(head);
                }
                wait_enter();
                break;

            case 0:
                if (data_modified && head) {
                    printf("\n存在未保存的修改，是否保存? (y/n): ");
                    char confirm;
                    scanf("%c", &confirm);
                    clear_input_buffer();
                    if (confirm == 'y' || confirm == 'Y') {
                        save_students(head);
                    }
                }
                running = 0;
                break;

            default:
                printf("无效选项，请重新输入!\n");
                break;
        }
    }

    /* 释放链表内存 */
    free_list(head);
    printf("\n感谢使用学生成绩管理系统，再见!\n");
    return 0;
}
