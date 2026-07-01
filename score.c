/**
 * score.c — 成绩录入、修改、查询
 */

#include "student.h"

extern int data_modified;

float read_score(const char *course_name) {
    float score;
    int valid = 0;
    do {
        printf("  %s成绩 (0-100, -1缺考): ", course_name);
        if (scanf("%f", &score) != 1) {
            printf("  输入无效，请输入数字!\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();
        if (score == -1.0f) {
            valid = 1;
        } else if (score >= 0.0f && score <= 100.0f) {
            valid = 1;
        } else {
            printf("  成绩必须在 0-100 之间，缺考请输入 -1!\n");
        }
    } while (!valid);
    return score;
}

void enter_scores(StudentNode *head) {
    char id[MAX_ID_LEN];
    printf("\n--- 成绩录入 ---\n");
    printf("请输入学生学号: ");
    scanf("%15s", id);
    clear_input_buffer();

    StudentNode *node = find_student(head, id);
    if (!node) {
        printf("未找到学号为 %s 的学生! 请先在基本信息管理中新增。\n", id);
        wait_enter();
        return;
    }

    printf("为 %s (%s) 录入成绩:\n", node->data.name, node->data.id);
    for (int i = 0; i < COURSE_COUNT; i++) {
        node->data.scores[i] = read_score(COURSE_NAMES[i]);
    }

    calc_student(&node->data);
    data_modified = 1;
    printf("\n成绩录入成功!\n");
    wait_enter();
}

void modify_scores(StudentNode *head) {
    char id[MAX_ID_LEN];
    printf("\n--- 成绩修改 ---\n");
    printf("请输入学生学号: ");
    scanf("%15s", id);
    clear_input_buffer();

    StudentNode *node = find_student(head, id);
    if (!node) {
        printf("未找到学号为 %s 的学生!\n", id);
        wait_enter();
        return;
    }

    printf("%s (%s) 当前成绩:\n", node->data.name, node->data.id);
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (node->data.scores[i] < 0)
            printf("  %s: 缺考\n", COURSE_NAMES[i]);
        else
            printf("  %s: %.1f\n", COURSE_NAMES[i], node->data.scores[i]);
    }

    printf("\n重新录入成绩:\n");
    for (int i = 0; i < COURSE_COUNT; i++) {
        node->data.scores[i] = read_score(COURSE_NAMES[i]);
    }

    calc_student(&node->data);
    data_modified = 1;
    printf("\n成绩修改成功!\n");
    wait_enter();
}

void query_scores(StudentNode *head) {
    char id[MAX_ID_LEN];
    printf("\n--- 成绩查询 ---\n");
    printf("请输入学生学号: ");
    scanf("%15s", id);
    clear_input_buffer();

    StudentNode *node = find_student(head, id);
    if (!node) {
        printf("未找到学号为 %s 的学生!\n", id);
        wait_enter();
        return;
    }

    calc_student(&node->data);
    printf("\n%s (%s) 成绩:\n", node->data.name, node->data.id);
    print_separator(40);
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (node->data.scores[i] < 0)
            printf("  %-16s 缺考\n", COURSE_NAMES[i]);
        else
            printf("  %-16s %.1f\n", COURSE_NAMES[i], node->data.scores[i]);
    }
    print_separator(40);
    printf("  总    分         %.1f\n", node->data.total);
    printf("  平均分           %.2f\n", node->data.avg);
    print_separator(40);
    wait_enter();
}

void manage_scores(StudentNode *head) {
    int running = 1;
    while (running) {
        print_sub_menu("成绩管理");
        printf("  1. 成绩录入\n");
        printf("  2. 成绩修改\n");
        printf("  3. 成绩查询\n");
        printf("  0. 返回主菜单\n");
        printf("  请选择 (0-3): ");

        int choice;
        if (scanf("%d", &choice) != 1) {
            printf("无效输入!\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: enter_scores(head);   break;
            case 2: modify_scores(head);  break;
            case 3: query_scores(head);   break;
            case 0: running = 0;          break;
            default: printf("无效选项，请重新输入!\n"); break;
        }
    }
}
