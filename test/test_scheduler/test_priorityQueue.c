
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <unity.h>

#ifdef ESP_PLATFORM
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#endif

#include "priorityQueue.h"

#define CAPACITY 5

static priorityQueue queue;

// ============================================================
// Test comparator
// ============================================================

static bool compareUint32(void* a, void* b) {
    return *(uint32_t*)a < *(uint32_t*)b;
}

// ============================================================
// Unity setup / teardown
// ============================================================

void setUp(void) {
    TEST_ASSERT_TRUE(PqInit(&queue, CAPACITY, compareUint32));
}

void tearDown(void) {
    PqDestroy(&queue);
}

// ============================================================
// 1. Initialization and destruction
// ============================================================

void test_init_creates_empty_queue(void) {
    TEST_ASSERT_TRUE(PqIsEmpty(&queue));
    TEST_ASSERT_EQUAL_UINT32(0, PqGetSize(&queue));
    TEST_ASSERT_NULL(PqPeek(&queue));
}

void test_init_rejects_invalid_arguments(void) {
    priorityQueue q = {0};

    TEST_ASSERT_FALSE(PqInit(&q, 0, compareUint32));
    TEST_ASSERT_FALSE(PqInit(&q, CAPACITY, NULL));
}

void test_destroy_releases_queue_and_allows_reinitialization(void) {
    uint32_t value = 10;

    TEST_ASSERT_TRUE(PqAddItem(&queue, &value));

    PqDestroy(&queue);

    TEST_ASSERT_TRUE(PqInit(&queue, CAPACITY, compareUint32));

    TEST_ASSERT_TRUE(PqIsEmpty(&queue));
    TEST_ASSERT_EQUAL_UINT32(0, PqGetSize(&queue));
}

// ============================================================
// 2. State inspection
// ============================================================

void test_empty_queue_reports_correct_state(void) {
    TEST_ASSERT_TRUE(PqIsEmpty(&queue));
    TEST_ASSERT_EQUAL_UINT32(0, PqGetSize(&queue));
}

void test_nonempty_queue_reports_correct_state(void) {
    uint32_t a = 10;
    uint32_t b = 20;

    TEST_ASSERT_TRUE(PqAddItem(&queue, &a));

    TEST_ASSERT_FALSE(PqIsEmpty(&queue));
    TEST_ASSERT_EQUAL_UINT32(1, PqGetSize(&queue));

    TEST_ASSERT_TRUE(PqAddItem(&queue, &b));

    TEST_ASSERT_FALSE(PqIsEmpty(&queue));
    TEST_ASSERT_EQUAL_UINT32(2, PqGetSize(&queue));
}

// ============================================================
// 3. Insertion
// ============================================================

void test_add_item_increases_queue_size(void) {
    uint32_t value = 10;

    TEST_ASSERT_TRUE(PqAddItem(&queue, &value));

    TEST_ASSERT_EQUAL_UINT32(1, PqGetSize(&queue));
}

void test_add_item_preserves_pointer(void) {
    uint32_t value = 10;

    TEST_ASSERT_TRUE(PqAddItem(&queue, &value));

    TEST_ASSERT_EQUAL_PTR(&value, PqPeek(&queue));
}

void test_add_item_maintains_min_heap_property(void) {
    uint32_t a = 10;
    uint32_t b = 4;

    TEST_ASSERT_TRUE(PqAddItem(&queue, &a));
    TEST_ASSERT_EQUAL_UINT32(10, *(uint32_t*)PqPeek(&queue));

    TEST_ASSERT_TRUE(PqAddItem(&queue, &b));
    TEST_ASSERT_EQUAL_UINT32(4, *(uint32_t*)PqPeek(&queue));
}

void test_add_item_rejects_when_queue_is_full(void) {
    uint32_t values[] = {10, 20, 30, 40, 50};

    for (size_t i = 0; i < CAPACITY; i++) {
        TEST_ASSERT_TRUE(PqAddItem(&queue, &values[i]));
    }

    uint32_t extra = 5;

    TEST_ASSERT_FALSE(PqAddItem(&queue, &extra));
    TEST_ASSERT_EQUAL_UINT32(CAPACITY, PqGetSize(&queue));
}

// ============================================================
// 4. Peek
// ============================================================

void test_peek_returns_null_when_empty(void) {
    TEST_ASSERT_NULL(PqPeek(&queue));
}

void test_peek_returns_highest_priority_item(void) {
    uint32_t a = 10;
    uint32_t b = 4;
    uint32_t c = 20;

    PqAddItem(&queue, &a);
    PqAddItem(&queue, &b);
    PqAddItem(&queue, &c);

    TEST_ASSERT_EQUAL_UINT32(4, *(uint32_t*)PqPeek(&queue));
}

void test_peek_does_not_remove_item(void) {
    uint32_t a = 10;
    uint32_t b = 4;

    PqAddItem(&queue, &a);
    PqAddItem(&queue, &b);

    void* firstPeek = PqPeek(&queue);
    void* secondPeek = PqPeek(&queue);

    TEST_ASSERT_EQUAL_PTR(firstPeek, secondPeek);
    TEST_ASSERT_EQUAL_PTR(&b, firstPeek);
    TEST_ASSERT_EQUAL_UINT32(2, PqGetSize(&queue));
}

// ============================================================
// 5. Pop
// ============================================================

void test_pop_returns_null_when_empty(void) {
    TEST_ASSERT_NULL(PqPop(&queue));
}

void test_pop_returns_highest_priority_item(void) {
    uint32_t a = 10;
    uint32_t b = 4;

    PqAddItem(&queue, &a);
    PqAddItem(&queue, &b);

    uint32_t* popped = PqPop(&queue);

    TEST_ASSERT_NOT_NULL(popped);
    TEST_ASSERT_EQUAL_PTR(&b, popped);
    TEST_ASSERT_EQUAL_UINT32(4, *popped);
}

void test_pop_decreases_queue_size(void) {
    uint32_t a = 10;
    uint32_t b = 4;

    PqAddItem(&queue, &a);
    PqAddItem(&queue, &b);

    PqPop(&queue);

    TEST_ASSERT_EQUAL_UINT32(1, PqGetSize(&queue));
}

void test_pop_single_item_leaves_queue_empty(void) {
    uint32_t value = 10;

    PqAddItem(&queue, &value);

    TEST_ASSERT_EQUAL_PTR(&value, PqPop(&queue));

    TEST_ASSERT_TRUE(PqIsEmpty(&queue));
    TEST_ASSERT_EQUAL_UINT32(0, PqGetSize(&queue));
    TEST_ASSERT_NULL(PqPeek(&queue));
}

// ============================================================
// 6. Integration tests
// ============================================================

void test_pop_returns_items_in_priority_order(void) {
    uint32_t values[] = {50, 10, 30, 20, 40};
    uint32_t expected[] = {10, 20, 30, 40, 50};

    for (size_t i = 0; i < CAPACITY; i++) {
        TEST_ASSERT_TRUE(PqAddItem(&queue, &values[i]));
    }

    for (size_t i = 0; i < CAPACITY; i++) {
        uint32_t* item = PqPop(&queue);

        TEST_ASSERT_NOT_NULL(item);
        TEST_ASSERT_EQUAL_UINT32(expected[i], *item);

        TEST_ASSERT_EQUAL_UINT32(
            CAPACITY - i - 1,
            PqGetSize(&queue)
        );
    }

    TEST_ASSERT_TRUE(PqIsEmpty(&queue));
}

void test_interleaved_insertions_and_removals(void) {
    uint32_t values[] = {20, 5, 15, 30, 10, 2};

    // Fill the queue.
    for (size_t i = 0; i < CAPACITY; i++) {
        TEST_ASSERT_TRUE(PqAddItem(&queue, &values[i]));
    }

    // Remove the smallest element.
    TEST_ASSERT_EQUAL_UINT32(5, *(uint32_t*)PqPop(&queue));

    // Insert the sixth element.
    TEST_ASSERT_TRUE(PqAddItem(&queue, &values[5]));

    // Remove the next smallest element.
    TEST_ASSERT_EQUAL_UINT32(2, *(uint32_t*)PqPop(&queue));

    // Insert another high-priority element.
    uint32_t newValue = 1;
    TEST_ASSERT_TRUE(PqAddItem(&queue, &newValue));

    // Verify remaining ordering.
    uint32_t expected[] = {1, 10, 15, 20, 30};

    for (size_t i = 0; i < 5; i++) {
        uint32_t* item = PqPop(&queue);

        TEST_ASSERT_NOT_NULL(item);
        TEST_ASSERT_EQUAL_UINT32(expected[i], *item);
    }

    TEST_ASSERT_TRUE(PqIsEmpty(&queue));
}

void test_duplicate_values_are_handled_correctly(void) {
    uint32_t values[] = {5, 3, 3, 8, 5};

    for (size_t i = 0; i < CAPACITY; i++) {
        TEST_ASSERT_TRUE(PqAddItem(&queue, &values[i]));
    }

    uint32_t expected[] = {3, 3, 5, 5, 8};

    for (size_t i = 0; i < CAPACITY; i++) {
        uint32_t* item = PqPop(&queue);

        TEST_ASSERT_NOT_NULL(item);
        TEST_ASSERT_EQUAL_UINT32(expected[i], *item);
    }

    TEST_ASSERT_TRUE(PqIsEmpty(&queue));
}

// ============================================================
// Test runner
// ============================================================

static int run_all_tests(void) {
    UNITY_BEGIN();

    // Initialization
    RUN_TEST(test_init_creates_empty_queue);
    RUN_TEST(test_init_rejects_invalid_arguments);
    RUN_TEST(test_destroy_releases_queue_and_allows_reinitialization);

    // State
    RUN_TEST(test_empty_queue_reports_correct_state);
    RUN_TEST(test_nonempty_queue_reports_correct_state);

    // Insertion
    RUN_TEST(test_add_item_increases_queue_size);
    RUN_TEST(test_add_item_preserves_pointer);
    RUN_TEST(test_add_item_maintains_min_heap_property);
    RUN_TEST(test_add_item_rejects_when_queue_is_full);

    // Peek
    RUN_TEST(test_peek_returns_null_when_empty);
    RUN_TEST(test_peek_returns_highest_priority_item);
    RUN_TEST(test_peek_does_not_remove_item);

    // Pop
    RUN_TEST(test_pop_returns_null_when_empty);
    RUN_TEST(test_pop_returns_highest_priority_item);
    RUN_TEST(test_pop_decreases_queue_size);
    RUN_TEST(test_pop_single_item_leaves_queue_empty);

    // Integration
    RUN_TEST(test_pop_returns_items_in_priority_order);
    RUN_TEST(test_interleaved_insertions_and_removals);
    RUN_TEST(test_duplicate_values_are_handled_correctly);

    return UNITY_END();
}

#ifdef ESP_PLATFORM

#ifdef __cplusplus
extern "C"
#endif
void app_main(void) {
    run_all_tests();
}

#else

int main(void) {
    return run_all_tests();
}

#endif
