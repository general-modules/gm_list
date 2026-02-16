/**
 * @file      example_list.c
 * @brief     双向链表模块示例代码
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-16 16:24:04
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "user_list.h"

/**
 * @brief 程序入口
 *
 * @param[in] argc: 参数个数
 * @param[in] argv: 参数列表
 *
 * @return 成功: 0
 * @return 失败: 其它
 */
int main(int argc, char *argv[])
{
    printf("init user list\n");
    user_list_init();

    printf("user list size: %ld\n", user_list_get_size());

    char name[20] = "name1";
    printf("find user by name: %s\n", name);
    if (user_list_find_node_by_name(NULL, name) == 0)
    {
        printf("found %s\n", name);
    }
    else
    {
        printf("not found %s\n", name);
    }

    for (uint8_t i = 1; i <= 5; i++)
    {
        user_list_node_data_t node_data = {0};
        memset(&node_data, 0, sizeof(node_data));

        snprintf(node_data.name, sizeof(node_data.name), "name%d", i);
        node_data.age = (i * 10);

        int ret = user_list_add_node_tail(node_data);
        if (ret == 0)
        {
            printf("add node tail success. name: %s, age: %d\n", node_data.name, node_data.age);
        }
        else
        {
            printf("add node tail failed. name: %s, age: %d, ret: %d\n", node_data.name, node_data.age, ret);
        }
    }

    printf("user list size: %ld\n", user_list_get_size());

    printf("show all node data\n");
    user_list_traverse();

    printf("find user by name: %s\n", name);
    if (user_list_find_node_by_name(NULL, name) == 0)
    {
        printf("found %s\n", name);
    }
    else
    {
        printf("not found %s\n", name);
    }

    user_list_node_data_t node_data = {0};
    memset(&node_data, 0, sizeof(node_data));
    if (user_list_find_node_by_name(&node_data, name) == 0)
    {
        printf("found %s, age: %d\n", node_data.name, node_data.age);
    }
    else
    {
        printf("not found %s\n", name);
    }

    strcpy(node_data.name, "name1");
    node_data.age = 100;
    int ret = user_list_update_node_by_name(node_data, "name1");
    if (ret > 0)
    {
        printf("found node and update success. name: %s, age: %d, ret: %d\n", node_data.name, node_data.age, ret);
    }
    else if (ret == 0)
    {
        printf("not found node and insert success. name: %s, age: %d, ret: %d\n", node_data.name, node_data.age, ret);
    }
    else
    {
        printf("update node failed. name: %s, age: %d, ret: %d\n", node_data.name, node_data.age, ret);
    }

    memset(&node_data, 0, sizeof(node_data));
    if (user_list_find_node_by_name(&node_data, name) == 0)
    {
        printf("found %s, age: %d\n", node_data.name, node_data.age);
    }
    else
    {
        printf("not found %s\n", name);
    }

    user_list_delete_node(node_data);

    strcpy(node_data.name, "name6");
    node_data.age = 100;
    ret = user_list_update_node_by_name(node_data, "name6");
    if (ret > 0)
    {
        printf("found node and update success. name: %s, age: %d, ret: %d\n", node_data.name, node_data.age, ret);
    }
    else if (ret == 0)
    {
        printf("not found node and insert success. name: %s, age: %d, ret: %d\n", node_data.name, node_data.age, ret);
    }
    else
    {
        printf("update node failed. name: %s, age: %d, ret: %d\n", node_data.name, node_data.age, ret);
    }

    printf("show all node data\n");
    user_list_traverse();

    user_list_delete_all_node();

    printf("user list size: %ld\n", user_list_get_size());

    return 0;
}
