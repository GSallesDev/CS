/**
 * Author: pathosdev
 * Date: 02-12-2026
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>

#define ANSWER_SIZE 2

static struct {
    int* nums_reference;
} S;

static int comp(const void* a, const void* b) {
    int idx_a = *(const int*)a;
    int idx_b = *(const int*)b;
    int va = S.nums_reference[idx_a];
    int vb = S.nums_reference[idx_b];
    if (va < vb) return -1;
    if (va > vb) return 1;

    if (idx_a < idx_b) return -1;
    if (idx_a > idx_b) return 1;
    return 0;
}

static int binsearch(
    const int* nums,
    const int* link,
    bool* mask,
    int size,
    int n
) {
    int low = 0;
    int high = size - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int idx = link[mid];

        if (nums[idx] == n) {
            int left = mid;

            while (left >= low && nums[link[left]] == n) {
                if (!mask[link[left]]) {
                    mask[link[left]] = true;
                    return link[left];
                }
                left--;
            }

            int right = mid + 1;

            while (right <= high && nums[link[right]] == n) {
                if (!mask[link[right]]) {
                    mask[link[right]] = true;
                    return link[right];
                }
                right++;
            }

            return -1;

        } else if (nums[idx] < n) {
            low = mid + 1;

        } else {
            high = mid - 1;
        }
    }

    return -1;
}

static int sign(int x) {
    return (x > 0) - (x < 0);
}

int* twoSum(
    int* nums,
    int nums_size,
    int target,
    int* return_size
) {
    size_t m = (target >> 1) + 1;

    int* link = (int*)malloc(sizeof(int) * nums_size);
    for (int i = 0; i < nums_size; ++i) link[i] = i;

    S.nums_reference = nums;
    qsort(link, nums_size, sizeof(int), comp);

    bool* mask = calloc(nums_size, sizeof(bool));
    int* idxs = (int*)malloc(sizeof(int) * ANSWER_SIZE);

    bool fallback = (m > nums_size);
    // With negative values, there is no fixed starting point;
    // in theory, I could offset by the minimum value, maybe later.
    for (int i = 0; i < nums_size; ++i) {
        if (sign(nums[i]) < 0) {
            fallback = true;
            break;
        }
    }

    if (fallback) {
        for (int i = 0; i < nums_size; ++i) {
            for (int j = i + 1; j < nums_size; ++j) {
                if (nums[link[i]] + nums[link[j]] == target) {
                    idxs[0] = link[i];
                    idxs[1] = link[j];
                    free(link);
                    free(mask);
                    (*return_size) = ANSWER_SIZE;
                    return idxs;
                }
            }
        }
    }

    for (int n = 0; n < m; ++n) {
        // n + (t - n) = t
        // n \in S and (t - n) \in S -> (x, y)
        int a = binsearch(nums, link, mask, nums_size, n);
        int b = binsearch(nums, link, mask, nums_size, target - n);
        if (a > -1 && b > -1) {
            idxs[0] = a;
            idxs[1] = b;
            free(link);
            free(mask);
            (*return_size) = ANSWER_SIZE;
            return idxs;
        }
    }
    
    free(link);
    free(mask);

    (*return_size) = 0;
    return idxs;
}
