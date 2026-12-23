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
#define WC_CORE_API_VERSION 1
#define WC_STAT_COUNT 8

#ifdef __cplusplus
extern "C" {
#endif

typedef struct wc_tree wc_tree;

WC_API int32_t wc_core_api_version(void);

WC_API wc_tree *wc_tree_create(void);              /* NULL on failure */
WC_API void wc_tree_destroy(wc_tree *tree);

/* 1 if the skill was gained, 0 otherwise. Names are UTF-8. */
WC_API int32_t wc_tree_gain_skill(wc_tree *tree, const char *name);
/* Number of points refunded. */
WC_API int32_t wc_tree_refund_skill(wc_tree *tree, const char *name);
/* Indexed by SkillTree::Stat_e. present[i] is 0 if no owned node gives that stat. */
WC_API void wc_tree_get_bonuses(const wc_tree *tree, float values[WC_STAT_COUNT], uint8_t present[WC_STAT_COUNT]);

#ifdef __cplusplus
}
#endif
