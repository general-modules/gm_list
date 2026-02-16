/**
 * @file      user_list.h
 * @brief     用户链表头文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-16 16:23:55
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#ifndef __USER_LIST_H
#define __USER_LIST_H

#include <stdint.h>
#include <stdbool.h>

#include "gm_list.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 用户链表节点数据
typedef struct
{
    char name[20]; // 姓名
    uint8_t age;   // 年龄
} user_list_node_data_t;

// 用户链表节点定义
typedef struct
{
    user_list_node_data_t node_data; // 节点数据
    gm_list_head_t list;             // 内核链表
} user_list_node_t;

/**
 * @brief 初始化用户链表
 */
void user_list_init(void);

/**
 * @brief 向用户链表头插入节点
 *
 * @param[in] node_data: 待插入节点数据
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int user_list_add_node_head(const user_list_node_data_t node_data);

/**
 * @brief 向用户链表尾插入节点
 *
 * @param[in] node_data: 待插入节点数据
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int user_list_add_node_tail(const user_list_node_data_t node_data);

/**
 * @brief 遍历用户链表
 */
void user_list_traverse(void);

/**
 * @brief 删除指定节点
 *
 * @note 删除所有符合要求的节点
 *
 * @param[in] node_data: 待删除节点数据
 */
void user_list_delete_node(const user_list_node_data_t node_data);

/**
 * @brief 删除所有节点
 */
void user_list_delete_all_node(void);

/**
 * @brief 判断用户链表是否为空
 *
 * @return true : 为空
 * @return false: 不为空
 */
bool user_list_is_empty(void);

/**
 * @brief 获取用户链表长度
 *
 * @return size_t: 链表长度
 */
size_t user_list_get_size(void);

/**
 * @brief 根据姓名查找节点
 *
 * @param[in,out] node_data: 获取到的节点数据，输入为 NUL L时，不获取节点数据，只判断是否有对应信息
 * @param[in]     name     : 待查找的姓名
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int user_list_find_node_by_name(user_list_node_data_t *node_data, const char *name);

/**
 * @brief 根据姓名更新节点数据
 *
 * @note 1. 若不存在指定姓名的节点，则插入新节点
 *       2. 若存在多个指定姓名的节点，则更新所有
 *
 * @param[in] node_data: 待更新节点数据
 * @param[in] name     : 待更新节点的姓名
 *
 * @return >0: 存在指定姓名的节点，已更新
 * @return 0 : 不存在指定姓名的节点，已插入新节点
 * @return <0: 失败
 */
int user_list_update_node_by_name(const user_list_node_data_t node_data, const char *name);

#ifdef __cplusplus
}
#endif

#endif // __USER_LIST_H
