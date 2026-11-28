#pragma once

#if defined(__x86_64__) || defined(__i386__)
#if defined(__clang__)
#define LC_TARGET_PRAGMA(directive) _Pragma(#directive)
#define LC_SKYLAKE_BEGIN                             \
    LC_TARGET_PRAGMA(                                \
        clang attribute push(                        \
            __attribute__((target("arch=skylake"))), \
            apply_to = function))
#define LC_SKYLAKE_END _Pragma("clang attribute pop")
#elif defined(__GNUC__)
#define LC_SKYLAKE_BEGIN \
    _Pragma("GCC push_options") _Pragma("GCC target(\"arch=skylake\")")
#define LC_SKYLAKE_END _Pragma("GCC pop_options")
#endif
#endif

#ifndef LC_SKYLAKE_BEGIN
#define LC_SKYLAKE_BEGIN
#define LC_SKYLAKE_END
#endif
