/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-11-16
* Description: 布谷鸟hash法处理二维数组. 使用者需要先定义几个宏, 再引用此头文件
******************************************************************************/
#ifndef _CUCKOO_ARRAY_H_
#define _CUCKOO_ARRAY_H_

#ifdef __cplusplus
extern "C" {
#endif









static inline int _cuckoo_array_hash_first_bkt_index(U32 hash_factor)
{
    return hash_factor & (CUCKOO_ARRAY_BUCKET_NUM - 1);
}

static inline int _cuckoo_array_hash_second_bkt_index(U32 hash_factor)
{
    int first_index;
    int index;

    first_index = _cuckoo_array_hash_first_bkt_index(hash_factor);
    index = ((hash_factor >> 16) ^ hash_factor) & (CUCKOO_ARRAY_BUCKET_NUM - 1);

    if (index == first_index) {
        index = ((hash_factor >> 7) ^ 0x5bd1e995) & (CUCKOO_ARRAY_BUCKET_NUM - 1);
        if (index == first_index) {
            index = (~index) & (CUCKOO_ARRAY_BUCKET_NUM - 1);
        }
    }

    return index;
}


static inline int _cuckoo_array_hash_peer_bkt_index(U32 hash_factor, int cur_index)
{
    int bkt_index = _cuckoo_array_hash_first_bkt_index(hash_factor);

    if (bkt_index == cur_index) {
        bkt_index = _cuckoo_array_hash_second_bkt_index(hash_factor);
    }

    return bkt_index;
}

static inline int _cuckoo_array_hash_find_in_bkt(int bkt_index, void *key)
{
    for (int i=0; i<CUCKOO_ARRAY_BUCKET_DEPTH; i++) {
        if (_cuckoo_array_cmp(&g_cuckoo_array[bkt_index][i], key) == 0) {
            return (bkt_index * CUCKOO_ARRAY_BUCKET_DEPTH) + i;
        }
    }

    return -1;
}


static int _cuckoo_array_hash_add_2_bkt(int bkt_index, void *node)
{
    for (int i=0; i<CUCKOO_ARRAY_BUCKET_DEPTH; i++) {
        if (! _cuckoo_array_is_vaild(&g_cuckoo_array[bkt_index][i])) {
            g_cuckoo_array[bkt_index][i] = *(typeof(g_cuckoo_array[0][0]) *)node;
            return i;
        }
    }

    return -1;
}


static inline int _cuckoo_array_hash_kick(int bkt_index)
{
    for (int i=0; i<CUCKOO_ARRAY_BUCKET_DEPTH; i++) {
        U32 hash_factor = _cuckoo_array_hash_by_node(&g_cuckoo_array[bkt_index][i]);

        
        int peer_bkt = _cuckoo_array_hash_peer_bkt_index(hash_factor, bkt_index);

        
        int added_index = _cuckoo_array_hash_add_2_bkt(peer_bkt, &g_cuckoo_array[bkt_index][i]);
        if (added_index >= 0) {
            return i;
        }
    }

    return -1;
}


static inline int _cuckoo_array_hash_kick_add_2_bkt(int bkt_index, void *node)
{
    int index = _cuckoo_array_hash_kick(bkt_index);

    if (index >= 0) {
        g_cuckoo_array[bkt_index][index] = *(typeof(g_cuckoo_array[0][0]) *)node;
    }

    return index;
}

static inline int _cuckoo_array_hash_to_add_with_hash_factor(U32 hash_factor, void *node)
{
    int first_bkt_index = _cuckoo_array_hash_first_bkt_index(hash_factor);
    int second_bkt_index = _cuckoo_array_hash_second_bkt_index(hash_factor);
    int index;

    index = _cuckoo_array_hash_add_2_bkt(first_bkt_index, node);
    if (index >= 0) { return first_bkt_index * CUCKOO_ARRAY_BUCKET_DEPTH + index; }

    index = _cuckoo_array_hash_add_2_bkt(second_bkt_index, node);
    if (index >= 0) { return second_bkt_index * CUCKOO_ARRAY_BUCKET_DEPTH + index; }

    index = _cuckoo_array_hash_kick_add_2_bkt(first_bkt_index, node);
    if (index >= 0) { return first_bkt_index * CUCKOO_ARRAY_BUCKET_DEPTH + index; }

    index = _cuckoo_array_hash_kick_add_2_bkt(second_bkt_index, node);
    if (index >= 0) { return second_bkt_index * CUCKOO_ARRAY_BUCKET_DEPTH + index; }

    return -1;
}


static inline int CUCKOO_ARRAY_Find(U32 hash_factor, void *key)
{
    int first_bkt_index = _cuckoo_array_hash_first_bkt_index(hash_factor);
    int second_bkt_index;
    int find_index;

    find_index = _cuckoo_array_hash_find_in_bkt(first_bkt_index, key);
    if (find_index < 0) {
        second_bkt_index = _cuckoo_array_hash_second_bkt_index(hash_factor);
        find_index = _cuckoo_array_hash_find_in_bkt(second_bkt_index, key);
    }

    return find_index;
}



static inline int CUCKOO_ARRAY_Add(U32 hash_factor, void *node)
{
    return _cuckoo_array_hash_to_add_with_hash_factor(hash_factor, node);
}

static inline void * CUCKOO_ARRAY_Index2Node(int index)
{
    if ((index < 0) || (index >= (CUCKOO_ARRAY_BUCKET_NUM * CUCKOO_ARRAY_BUCKET_DEPTH))) {
        return NULL;
    }

    int bkt = index / CUCKOO_ARRAY_BUCKET_DEPTH;
    int index_in_bkt = index % CUCKOO_ARRAY_BUCKET_DEPTH;

    return &g_cuckoo_array[bkt][index_in_bkt];
}

#ifdef __cplusplus
}
#endif
#endif 
