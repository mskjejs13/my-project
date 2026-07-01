/**
 * student.c — 学生基本信息管理（新增/查询/修改/删除）
 */

#include "student.h"

/* 全局标记：是否有未保存的修改 */
extern int data_modified;

/* ---------- 工具函数 ---------- */

static int is_valid_id(const char *id) {
    if (id == NULL || id[0] == '\0') return 0;
    for (int i = 0; id[i]; i++)
        if (!isalnum((unsigned char)id[i])) return 0;
    return 1;
}

static int is_valid_name(const char *name) {
    if (name == NULL || name[0] == '\0') return 0;
    /* 姓名不能全是空格 */
    int has_char = 0;
    for (int i = 0; name[i]; i++)
        if (!isspace((unsigned char)name[i])) has_char = 1;
    return has_char;
}

/* ---------- 链表操作 ---------- */

StudentNode *find_student(StudentNode *head, const char *id) {
    StudentNode *cur = head;
    while (cur) {
        if (strcmp(cur->data.id, id) == 0)
            return cur;
        cur = cur->next;
    }
    return NULL;
}

int add_student(StudentNode **head) {
    Student stu;
    memset(&stu, 0, sizeof(stu));
    /* 初始化成绩为缺考 */
    for (int i = 0; i < COURSE_COUNT; i++)
        stu.scores[i] = -1.0f;

    printf("\n--- 新增学生 ---\n");
    printf("学号: ");
    scanf("%15s", stu.id);
    clear_input_buffer();

    if (!is_valid_id(stu.id)) {
        printf("错误: 学号不能为空或含非法字符!\n");
        return 1;
    }

    if (find_student(*head, stu.id)) {
        printf("错误: 学号 %s 已存在!\n", stu.id);
        return 1;
    }

    printf("姓名: ");
    fgets(stu.name, MAX_NAME_LEN, stdin);
    stu.name[strcspn(stu.name, "\n")] = '\0';

    if (!is_valid_name(stu.name)) {
        printf("错误: 姓名不能为空!\n");
        return 1;
    }

    printf("性别: ");
    scanf("%7s", stu.gender);
    clear_input_buffer();

    printf("班级: ");
    fgets(stu.class_name, MAX_CLASS_LEN, stdin);
    stu.class_name[strcspn(stu.class_name, "\n")] = '\0';

    /* 头插法 */
    StudentNode *node = (StudentNode *)malloc(sizeof(StudentNode));
    if (!node) {
        printf("错误: 内存分配失败!\n");
        return 1;
    }
    node->data = stu;
    node->next = *head;
    *head = node;

    data_modified = 1;
    printf("新增成功! 当前学生人数: %d\n", count_students(*head));
    return 0;
}

int modify_student(StudentNode *head) {
    char id[MAX_ID_LEN];
    printf("\n--- 修改学生信息 ---\n");
    printf("请输入要修改的学生学号: ");
    scanf("%15s", id);
    clear_input_buffer();

    StudentNode *node = find_student(head, id);
    if (!node) {
        printf("未找到学号为 %s 的学生!\n", id);
        return 1;
    }

    printf("当前信息:\n");
    print_student_header();
    print_student_row(&node->data);

    printf("\n修改姓名 (直接回车跳过): ");
    char input[MAX_NAME_LEN];
    fgets(input, MAX_NAME_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (is_valid_name(input))
        strcpy(node->data.name, input);

    printf("修改性别 (直接回车跳过): ");
    fgets(input, MAX_GENDER_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (input[0] != '\0')
        strcpy(node->data.gender, input);

    printf("修改班级 (直接回车跳过): ");
    fgets(input, MAX_CLASS_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (input[0] != '\0')
        strcpy(node->data.class_name, input);

    data_modified = 1;
    printf("修改成功!\n");
    return 0;
}

int delete_student(StudentNode **head) {
    char id[MAX_ID_LEN];
    printf("\n--- 删除学生 ---\n");
    printf("请输入要删除的学生学号: ");
    scanf("%15s", id);
    clear_input_buffer();

    StudentNode *cur = *head, *prev = NULL;
    while (cur && strcmp(cur->data.id, id) != 0) {
        prev = cur;
        cur = cur->next;
    }

    if (!cur) {
        printf("未找到学号为 %s 的学生!\n", id);
        return 1;
    }

    printf("确认删除以下学生?\n");
    print_student_header();
    print_student_row(&cur->data);

    printf("确认删除? (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    clear_input_buffer();

    if (confirm == 'y' || confirm == 'Y') {
        if (prev)
            prev->next = cur->next;
        else
            *head = cur->next;
        free(cur);
        data_modified = 1;
        printf("删除成功! 当前学生人数: %d\n", count_students(*head));
    } else {
        printf("已取消删除。\n");
    }
    return 0;
}

void query_student(StudentNode *head, const char *id) {
    StudentNode *node = find_student(head, id);
    if (!node) {
        printf("未找到学号为 %s 的学生!\n", id);
        return;
    }
    calc_student(&node->data);
    print_student_header();
    print_student_row(&node->data);
}

void manage_students(StudentNode **head) {
    int running = 1;
    while (running) {
        print_sub_menu("学生基本信息管理");
        printf("  1. 新增学生\n");
        printf("  2. 查询学生\n");
        printf("  3. 修改学生\n");
        printf("  4. 删除学生\n");
        printf("  5. 显示全部学生\n");
        printf("  0. 返回主菜单\n");
        printf("  请选择 (0-5): ");

        int choice;
        if (scanf("%d", &choice) != 1) {
            printf("无效输入，请输入数字!\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: add_student(head);     break;
            case 2: {
                char id[MAX_ID_LEN];
                printf("请输入学号: ");
                scanf("%15s", id);
                clear_input_buffer();
                query_student(*head, id);
                break;
            }
            case 3: modify_student(*head);  break;
            case 4: delete_student(head);   break;
            case 5: show_all_students(*head); break;
            case 0: running = 0;           break;
            default: printf("无效选项，请重新输入!\n"); break;
        }

        if (choice >= 1 && choice <= 5)
            wait_enter();
    }
}
