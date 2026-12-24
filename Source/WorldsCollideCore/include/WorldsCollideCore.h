/* Public C interface of WorldsCollide.Core. The game only uses what is declared here.
   Plain C types only: Unreal and the core may use different C++ standard libraries. */
#pragma once

#include <stdint.h>

#if defined(_WIN32)
  #if defined(WC_CORE_BUILD)
    #define WC_API __declspec(dllexport)
  #else
    #define WC_API __declspec(dllimport)
  #endif
#else
  #define WC_API __attribute__((visibility("default")))
#endif

/* Bump whenever a function below changes. */
#define WC_CORE_API_VERSION 2
#define WC_STAT_COUNT 8
/* Slots: 0-26 inventory, 27-30 armor, 31-39 hotbar, 40 offhand. */
#define WC_INVENTORY_SLOT_COUNT 41
/* Room for the longest item ID and its terminating zero. */
#define WC_ITEM_ID_CAPACITY 128

#ifdef __cplusplus
extern "C" {
#endif

typedef struct wc_tree wc_tree;
typedef struct wc_player wc_player;

WC_API int32_t wc_core_api_version(void);

WC_API wc_tree *wc_tree_create(void);              /* NULL on failure */
WC_API void wc_tree_destroy(wc_tree *tree);

/* 1 if the skill was gained, 0 otherwise. Names are UTF-8. */
WC_API int32_t wc_tree_gain_skill(wc_tree *tree, const char *name);
/* Number of points refunded. */
WC_API int32_t wc_tree_refund_skill(wc_tree *tree, const char *name);
/* Indexed by SkillTree::Stat_e. present[i] is 0 if no owned node gives that stat. */
WC_API void wc_tree_get_bonuses(const wc_tree *tree, float values[WC_STAT_COUNT], uint8_t present[WC_STAT_COUNT]);

/* Items and players. Call these from one thread only. */

/* Registers a data-only item, once per process. 1 if the ID is now registered with
   this max stack; 0 if the ID is malformed or already has a different max stack. */
WC_API int32_t wc_item_register(const char *id, int32_t max_stack);

WC_API wc_player *wc_player_create(void);          /* NULL on failure */
WC_API void wc_player_destroy(wc_player *player);

/* Number of items that fit, from 0 to count. 0 if the ID is not registered. */
WC_API int32_t wc_inventory_add(wc_player *player, const char *id, int32_t count);
/* 1 and fills id and count if the slot holds something; otherwise 0, "" and 0. */
WC_API int32_t wc_inventory_get(wc_player *player, int32_t slot,
                                char id[WC_ITEM_ID_CAPACITY], int32_t *count);
/* These return 1 on success, 0 if nothing changed. */
WC_API int32_t wc_inventory_move(wc_player *player, int32_t to, int32_t from);
WC_API int32_t wc_inventory_split(wc_player *player, int32_t to, int32_t from, int32_t amount);
WC_API int32_t wc_inventory_consume(wc_player *player, int32_t slot, int32_t amount);
/* Destroys the whole stack. Read it first if it should drop into the world. */
WC_API int32_t wc_inventory_remove(wc_player *player, int32_t slot);

#ifdef __cplusplus
}
#endif
