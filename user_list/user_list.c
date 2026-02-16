/**
 * @file      user_list.c
 * @brief     用户链表源文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-16 16:23:48
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#include "user_list.h"

// 用户链表头节点定义
typedef struct
{
    size_t len;          // 链表长度(注意与获取链表长度返回值匹配)
    gm_list_head_t list; // 内核链表
} user_list_head_t;

// 用户链表头
static user_list_head_t s_user_list_head = {0};

// 用户链表互斥锁
static pthread_mutex_t s_user_list_mutex = PTHREAD_MUTEX_INITIALIZER;

void user_list_init(void)
{
    gm_list_init_head(&s_user_list_head.list);
    s_user_list_head.len = 0;
}

int user_list_add_node_head(const user_list_node_data_t node_data)
{
    user_list_node_t *new_node = (user_list_node_t *)malloc(sizeof(user_list_node_t));
    if (new_node == NULL)
    {
        return -1;
    }

    memcpy(&new_node->node_data, &node_data, sizeof(user_list_node_data_t));

    pthread_mutex_lock(&s_user_list_mutex);
    gm_list_add_head(&s_user_list_head.list, &new_node->list);
    s_user_list_head.len++;
    pthread_mutex_unlock(&s_user_list_mutex);

    return 0;
}

int user_list_add_node_tail(const user_list_node_data_t node_data)
{
    user_list_node_t *new_node = (user_list_node_t *)malloc(sizeof(user_list_node_t));
    if (new_node == NULL)
    {
        return -1;
    }

    memcpy(&new_node->node_data, &node_data, sizeof(user_list_node_data_t));

    pthread_mutex_lock(&s_user_list_mutex);
    gm_list_add_tail(&s_user_list_head.list, &new_node->list);
    s_user_list_head.len++;
    pthread_mutex_unlock(&s_user_list_mutex);

    return 0;
}

void user_list_traverse(void)
{
    pthread_mutex_lock(&s_user_list_mutex);

    uint8_t index = 1;
    user_list_node_t *pos_node = NULL; // 遍历得到的数据
    user_list_node_t *tmp_node = NULL; // 临时变量
    gm_list_for_each_entry_safe(pos_node, tmp_node, &s_user_list_head.list, list)
    {
        printf("user list data, index: %d, name: %s, age: %d\n", index++, pos_node->node_data.name,
               pos_node->node_data.age);
    }
    pthread_mutex_unlock(&s_user_list_mutex);
}

void user_list_delete_node(const user_list_node_data_t node_data)
{
    pthread_mutex_lock(&s_user_list_mutex);

    user_list_node_t *pos_node = NULL; // 遍历得到的数据
    user_list_node_t *tmp_node = NULL; // 临时变量
    gm_list_for_each_entry_safe(pos_node, tmp_node, &s_user_list_head.list, list)
    {
        if (memcmp(&pos_node->node_data, &node_data, sizeof(user_list_node_data_t)) == 0)
        {
            gm_list_delete(&pos_node->list);

            free(pos_node);
            pos_node = NULL;

            s_user_list_head.len >= 0 ? s_user_list_head.len-- : 0;
        }
    }

    pthread_mutex_unlock(&s_user_list_mutex);
}

void user_list_delete_all_node(void)
{
    pthread_mutex_lock(&s_user_list_mutex);

    user_list_node_t *pos_node = NULL; // 遍历得到的数据
    user_list_node_t *tmp_node = NULL; // 临时变量
    gm_list_for_each_entry_safe(pos_node, tmp_node, &s_user_list_head.list, list)
    {
        gm_list_delete(&pos_node->list);

        free(pos_node);
        pos_node = NULL;

        s_user_list_head.len >= 0 ? s_user_list_head.len-- : 0;
    }

    pthread_mutex_unlock(&s_user_list_mutex);
}

bool user_list_is_empty(void)
{
    return gm_list_is_empty(&s_user_list_head.list);
}

size_t user_list_get_size(void)
{
    return s_user_list_head.len;
}

int user_list_find_node_by_name(user_list_node_data_t *node_data, const char *name)
{
    if (name == NULL)
    {
        return -1;
    }

    pthread_mutex_lock(&s_user_list_mutex);

    bool found = false;
    user_list_node_t *pos_node = NULL; // 遍历得到的数据
    user_list_node_t *tmp_node = NULL; // 临时变量

    gm_list_for_each_entry_safe(pos_node, tmp_node, &s_user_list_head.list, list)
    {
        if (strcmp(pos_node->node_data.name, name) == 0)
        {
            if (node_data != NULL)
            {
                memcpy(node_data, &pos_node->node_data, sizeof(user_list_node_data_t));
            }

            found = true;

            break;
        }
    }

    pthread_mutex_unlock(&s_user_list_mutex);

    return found ? 0 : -2;
}

int user_list_update_node_by_name(const user_list_node_data_t node_data, const char *name)
{
    if (name == NULL)
    {
        return -1;
    }

    pthread_mutex_lock(&s_user_list_mutex);

    bool found = false;
    user_list_node_t *pos_node = NULL; // 遍历得到的数据
    user_list_node_t *tmp_node = NULL; // 临时变量

    gm_list_for_each_entry_safe(pos_node, tmp_node, &s_user_list_head.list, list)
    {
        if (strcmp(pos_node->node_data.name, name) == 0)
        {
            memcpy(&pos_node->node_data, &node_data, sizeof(user_list_node_data_t));
            found = true;
        }
    }

    pthread_mutex_unlock(&s_user_list_mutex);

    if (!found)
    {
        user_list_add_node_tail(node_data);

        return 0;
    }

    return 1;
}
