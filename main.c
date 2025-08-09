#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "cJSON.h"

struct Point {
    long double x;
    long double y;
};

long double decodeY(const char* value_str, int base) {
    long double result = 0.0;
    long double power = 1.0;
    int len = strlen(value_str);
    for (int i = len - 1; i >= 0; i--) {
        int digit = -1;
        if (value_str[i] >= '0' && value_str[i] <= '9') {
            digit = value_str[i] - '0';
        } else if (value_str[i] >= 'a' && value_str[i] <= 'f') {
            digit = value_str[i] - 'a' + 10;
        } else if (value_str[i] >= 'A' && value_str[i] <= 'F') {
            digit = value_str[i] - 'A' + 10;
        }
        if (digit < 0 || digit >= base) {
            return -1.0;
        }
        result += digit * power;
        power *= base;
    }
    return result;
}

long double findSecretC(const struct Point* points, int k) {
    long double secret_c = 0.0;
    for (int j = 0; j < k; ++j) {
        long double y_j = points[j].y;
        long double x_j = points[j].x;
        long double lagrange_basis = 1.0;
        for (int i = 0; i < k; ++i) {
            if (i == j) continue;
            long double x_i = points[i].x;
            lagrange_basis *= (-x_i) / (x_j - x_i);
        }
        secret_c += y_j * lagrange_basis;
    }
    return secret_c;
}

void solve_for_file(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (f == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return;
    }
    fseek(f, 0, SEEK_END);
    long length = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buffer = (char*)malloc(length + 1);
    fread(buffer, 1, length, f);
    fclose(f);
    buffer[length] = '\0';

    cJSON* data = cJSON_Parse(buffer);
    if (data == NULL) {
        free(buffer);
        return;
    }

    const cJSON* keys_obj = cJSON_GetObjectItemCaseSensitive(data, "keys");
    const cJSON* k_item = cJSON_GetObjectItemCaseSensitive(keys_obj, "k");
    int k = cJSON_GetNumberValue(k_item);

    struct Point* points = (struct Point*)malloc(k * sizeof(struct Point));
    int point_count = 0;
    cJSON* item = NULL;
    for (item = data->child; item != NULL; item = item->next) {
        if (strcmp(item->string, "keys") == 0) continue;
        if (point_count >= k) break;
        long double x = strtold(item->string, NULL);
        const cJSON* base_item = cJSON_GetObjectItemCaseSensitive(item, "base");
        const cJSON* value_item = cJSON_GetObjectItemCaseSensitive(item, "value");
        int base = atoi(cJSON_GetStringValue(base_item));
        const char* value_str = cJSON_GetStringValue(value_item);
        long double y = decodeY(value_str, base);
        points[point_count].x = x;
        points[point_count].y = y;
        point_count++;
    }

    long double secret = findSecretC(points, k);
    long long final_answer = (long long)round(secret);
    printf("Secret (c) for %s: %lld\n", filename, final_answer);

    cJSON_Delete(data);
    free(buffer);
    free(points);
}

int main() {
    printf("--- Catalog Placements Assignment Solution (in C) ---\n");
    solve_for_file("testcase1.json");
    solve_for_file("testcase2.json");
    return 0;
}
