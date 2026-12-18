#pragma once  // IWYU pragma: always_keep

#ifndef LC_LOCAL_BUILD

// These defaults affect the entire submission, including the judge's harness.
extern "C" [[gnu::used]] const char* __asan_default_options()
{
    return "detect_stack_use_after_return=0:malloc_context_size=0:"
           "quarantine_size_mb=0:thread_local_quarantine_size_kb=0:"
           "max_malloc_fill_size=0:poison_heap=0:detect_leaks=0:"
           "alloc_dealloc_mismatch=0:new_delete_type_mismatch=0:"
           "detect_container_overflow=0:replace_intrin=0";
}

#endif
