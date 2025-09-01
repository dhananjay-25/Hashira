#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"   // include cJSON header

// convert string in given base to decimal
long long toDecimal(const char *num, int base) {
    long long result = 0;
    for (int i = 0; num[i] != '\0'; i++) {
        int digit;
        if (num[i] >= '0' && num[i] <= '9')
            digit = num[i] - '0';
        else if (num[i] >= 'A' && num[i] <= 'Z')
            digit = num[i] - 'A' + 10;
        else if (num[i] >= 'a' && num[i] <= 'z')
            digit = num[i] - 'a' + 10;
        result = result * base + digit;
    }
    return result;
}

// read file into string
char *readFile(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        perror("File open error");
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    rewind(f);

    char *data = (char*)malloc(len + 1);
    fread(data, 1, len, f);
    data[len] = '\0';
    fclose(f);
    return data;
}

int main() {
    // read JSON file
    char *text = readFile("input.json");

    // parse JSON
    cJSON *root = cJSON_Parse(text);
    if (!root) {
        printf("Error before: [%s]\n", cJSON_GetErrorPtr());
        return 1;
    }

    int n = cJSON_GetObjectItem(root, "n")->valueint;
    int k = cJSON_GetObjectItem(root, "k")->valueint;

    cJSON *baseArr  = cJSON_GetObjectItem(root, "base");
    cJSON *valueArr = cJSON_GetObjectItem(root, "value");

    long long roots[n];
    for (int i = 0; i < n; i++) {
        int b = atoi(cJSON_GetArrayItem(baseArr, i)->valuestring);
        const char *val = cJSON_GetArrayItem(valueArr, i)->valuestring;
        roots[i] = toDecimal(val, b);
    }

    // polynomial coefficients
    int m = k - 1;
    long long coeff[m+1];
    coeff[0] = 1;
    for (int i = 1; i <= m; i++) coeff[i] = 0;

    // use first k roots
    for (int i = 0; i < k; i++) {
        long long r = roots[i];
        for (int j = i+1; j > 0; j--) {
            coeff[j] = coeff[j] - coeff[j-1]*r;
        }
    }

    printf("Constant term c = %lld\n", coeff[m]);

    // cleanup
    cJSON_Delete(root);
    free(text);
    return 0;
}
