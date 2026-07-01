/**
 * stats.c — 成绩统计、排序、列表显示
 */

#include "student.h"

void calc_student(Student *s) {
    s->total = 0.0f;
    int valid_count = 0;
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (s->scores[i] >= 0) {
            s->total += s->scores[i];
            valid_count++;
        }
    }
    s->avg = (valid_count > 0) ? (s->total / valid_count) : 0.0f;
}

void calc_all(StudentNode *head) {
    StudentNode *cur = head;
    while (cur) {
        calc_student(&cur->data);
        cur = cur->next;
    }
}

void show_all_students(StudentNode *head) {
    if (!head) {
        printf("\n当前无学生数据。\n");
        return;
    }

    calc_all(head);
    print_student_header();
    StudentNode *cur = head;
    while (cur) {
        print_student_row(&cur->data);
        cur = cur->next;
    }
    print_separator(95);
    printf("共 %d 名学生\n", count_students(head));
}

void show_course_stats(StudentNode *head) {
    if (!head) {
        printf("\n当前无学生数据。\n");
        return;
    }

    calc_all(head);

    float course_total[COURSE_COUNT] = {0};
    int   course_count[COURSE_COUNT] = {0};
    int   pass_count[COURSE_COUNT]   = {0};
    int   excellent_count[COURSE_COUNT] = {0};
    float course_max[COURSE_COUNT];
    float course_min[COURSE_COUNT];
    int   initialized[COURSE_COUNT] = {0};

    StudentNode *cur = head;
    while (cur) {
        for (int i = 0; i < COURSE_COUNT; i++) {
            float s = cur->data.scores[i];
            if (s >= 0) {
                course_total[i] += s;
                course_count[i]++;
                if (s >= 60)  pass_count[i]++;
                if (s >= 90)  excellent_count[i]++;

                if (!initialized[i]) {
                    course_max[i] = s;
                    course_min[i] = s;
                    initialized[i] = 1;
                } else {
                    if (s > course_max[i]) course_max[i] = s;
                    if (s < course_min[i]) course_min[i] = s;
                }
            }
        }
        cur = cur->next;
    }

    int total_students = count_students(head);

    printf("\n");
    printf("  ╔══════════════════════════════════════════════════════════════╗\n");
    printf("  ║                    成 绩 统 计 分 析                        ║\n");
    printf("  ╠══════════════╦══════════╦══════════╦══════════╦══════════════╣\n");
    printf("  ║    统计项    ║");
    for (int i = 0; i < COURSE_COUNT; i++)
        printf("  %-5s  ║", COURSE_NAMES[i]);
    printf("\n");
    printf("  ╠══════════════╬══════════╬══════════╬══════════╬══════════════╣\n");

    printf("  ║  平均分      ║");
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (course_count[i] > 0)
            printf("  %5.1f  ║", course_total[i] / course_count[i]);
        else
            printf("  %5s  ║", "N/A");
    }
    printf("\n");

    printf("  ║  最高分      ║");
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (initialized[i])
            printf("  %5.1f  ║", course_max[i]);
        else
            printf("  %5s  ║", "N/A");
    }
    printf("\n");

    printf("  ║  最低分      ║");
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (initialized[i])
            printf("  %5.1f  ║", course_min[i]);
        else
            printf("  %5s  ║", "N/A");
    }
    printf("\n");

    printf("  ║  及格率(%%)   ║");
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (course_count[i] > 0)
            printf("  %4.1f  ║", 100.0f * pass_count[i] / course_count[i]);
        else
            printf("  %5s  ║", "N/A");
    }
    printf("\n");

    printf("  ║  优秀率(%%)   ║");
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (course_count[i] > 0)
            printf("  %4.1f  ║", 100.0f * excellent_count[i] / course_count[i]);
        else
            printf("  %5s  ║", "N/A");
    }
    printf("\n");

    printf("  ╚══════════════╩══════════╩══════════╩══════════╩══════════════╝\n");
    printf("  学生总数: %d\n", total_students);
}

void sort_students(StudentNode *head, int by_course) {
    if (!head || !head->next) {
        printf("学生数量不足，无需排序。\n");
        return;
    }

    calc_all(head);

    /* 选择排序：交换结点数据而非指针 */
    StudentNode *i = head;
    while (i) {
        StudentNode *max_node = i;
        StudentNode *j = i->next;
        while (j) {
            float val_j, val_max;
            if (by_course < 0) {
                val_j   = j->data.total;
                val_max = max_node->data.total;
            } else {
                val_j   = j->data.scores[by_course];
                val_max = max_node->data.scores[by_course];
            }

            if (val_j > val_max) {
                max_node = j;
            } else if (val_j == val_max) {
                /* 总分/成绩相同时按学号升序 */
                if (strcmp(j->data.id, max_node->data.id) < 0)
                    max_node = j;
            }
            j = j->next;
        }
        if (max_node != i) {
            Student temp = i->data;
            i->data = max_node->data;
            max_node->data = temp;
        }
        i = i->next;
    }

    printf("\n排序完成！\n");
    show_all_students(head);
}

void manage_stats(StudentNode *head) {
    int running = 1;
    while (running) {
        print_sub_menu("成绩统计与排序");
        printf("  1. 课程统计（平均分/及格率/优秀率/最高最低分）\n");
        printf("  2. 显示全部学生\n");
        printf("  3. 按总分排序\n");
        printf("  4. 按%s成绩排序\n", COURSE_NAMES[0]);
        printf("  5. 按%s成绩排序\n", COURSE_NAMES[1]);
        printf("  6. 按%s成绩排序\n", COURSE_NAMES[2]);
        printf("  0. 返回主菜单\n");
        printf("  请选择 (0-6): ");

        int choice;
        if (scanf("%d", &choice) != 1) {
            printf("无效输入!\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: show_course_stats(head);     break;
            case 2: show_all_students(head);     break;
            case 3: sort_students(head, -1);     break;
            case 4: sort_students(head, 0);      break;
            case 5: sort_students(head, 1);      break;
            case 6: sort_students(head, 2);      break;
            case 0: running = 0;                 break;
            default: printf("无效选项，请重新输入!\n"); break;
        }

        if (choice >= 1 && choice <= 6)
            wait_enter();
    }
}
