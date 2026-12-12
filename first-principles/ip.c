#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int is_valid_ipv4(char *ip) {
    // 10.10.10.10
    char *p = ip;
    for (int part = 0; part < 4; part++) {
        int num = 0;
        int digits = 0;
        if (!isdigit((unsigned char)*p)) {
            return 0;
        }
        if (*p == '0' && isdigit((unsigned char)*(p + 1))) {
            return 0;
        }
        while (isdigit((unsigned char)*p)) {
            num = num * 10 + (*p - '0');
            digits++;
            if (digits > 3 || num > 255) {
                return 0;
            }
            p++;
        }
        if (part < 3) {
            if (*p != '.') {
                return 0;
            }
            p++;
        } 
        else {
            if (*p != '\0') {
                return 0;
            }
        }
    }
    return 1;
}

int is_hex_digit(char ch) {
    return (ch >= '0' && ch <= '9') ||
           (ch >= 'a' && ch <= 'f') ||
           (ch >= 'A' && ch <= 'F');
}

int is_valid_ipv6(char *ip) {
    // 2001:0db8:85a3:0000:0000:8a2e:0370:7334
    char *p = ip;
    for (int group = 0; group < 8; group++) {
        int digits = 0;
        while (is_hex_digit(*p)) {
            digits++;
            if (digits > 4) {
                return 0;
            }
            p++;
        }
        if (digits == 0) {
            return 0;
        }
        if (group < 7) {
            if (*p != ':') {
                return 0;
            }
            p++;
        } 
        else {
            if (*p != '\0') {
                return 0;
            }
        }
    }
    return 1;
}

char *validIPAddress(char *queryIP) {
    if (is_valid_ipv4(queryIP)) {
        return "IPv4";
    }
    if (is_valid_ipv6(queryIP)) {
        return "IPv6";
    }
    return "Neither";
}


int validate_ip_address(char *ip_address) {
    int parts = 0;

    while(*ip_address) {
        int num = 0;
        int digits = 0;
        if (!isdigit((unsigned char)*ip_address)) {
            return 0;
        }
        if (*ip_address == '0' && isdigit((unsigned char)*(ip_address + 1))) {
            return 0;
        }
        while (isdigit((unsigned char)*ip_address)) {
            num = num * 10 + (*ip_address - '0');
            digits++;
            if (digits > 3 || num > 255) {
                return 0;
            }
            ip_address++;
        }
        parts++;
        if (*ip_address == '.') {
            ip_address++;
            if (*ip_address == '\0') {
                return 0;
            }
        } else if (*ip_address != '\0') {
            return 0;
        }
    }

    return parts == 4;
}

char *defang_ip_address(char ip[]) {
    static char res[22];
    int ip_len = strlen(ip);
    int res_len = 0;
    for (int i = 0; i < ip_len; i++) {
        char ch = ip[i];
        if (ch == '.') {
            res[res_len++] = '[';
            res[res_len++] = '.';
            res[res_len++] = ']';
        } else {
            res[res_len++] = ch;
        }
    }
    res[res_len] = '\0';
    return res;
}

bool parse_ipv4(const char *ip_str, uint32_t *ip_out) {
    if (ip_str == NULL || ip_out == NULL) {
        return false;
    }

    uint32_t ip = 0;
    const char *p = ip_str;

    for (int i = 0; i < 4; i++) {
        if (!isdigit((unsigned char)*p)) {
            return false;
        }

        int value = 0;
        int digit_count = 0;

        while (isdigit((unsigned char)*p)) {
            value = value * 10 + (*p - '0');
            digit_count++;

            if (value > 255) {
                return false;
            }

            p++;
        }

        if (digit_count == 0) {
            return false;
        }

        ip = (ip << 8) | value;

        if (i < 3) {
            if (*p != '.') {
                return false;
            }
            p++;
        } else {
            if (*p != '\0') {
                return false;
            }
        }
    }

    *ip_out = ip;
    return true;
}

uint32_t prefix_to_mask(int prefix_len) {
    if (prefix_len == 0) {
        return 0;
    }
    // 0xFFFFFFFFu means a 32-bit unsigned value where all bits are 1
    // say prefix_len is 24 then 0xFFFFFFFFu << 8
    return 0xFFFFFFFFu << (32 - prefix_len); 
}

void print_binary_uint32(uint32_t value)
{
    for (int i = 31; i >= 0; i--) {
        uint32_t bit = (value >> i) & 1;
        printf("%u", bit);

        /*
         * Print space after every 8 bits,
         * except after the last group.
         */
        if (i % 8 == 0 && i != 0) {
            printf(" ");
        }
    }
}

// Print IPv4 address from 32-bit integer.
void print_ipv4(uint32_t ip) {
    printf("%u.%u.%u.%u",
           (ip >> 24) & 0xFF,
           (ip >> 16) & 0xFF,
           (ip >> 8) & 0xFF,
           ip & 0xFF);
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);

    printf("\n");
}

int ip_address_string_to_binary(char *ip, uint32_t *out) {
    // if(ip == NULL || out == NULL) {
    //     return -1;
    // }
    uint32_t res = 0;
    int nums[4];
    // int nums_idx = 0;
    int pos = 0;
    for(int part = 0; part < 4; part++) {
        int value = 0;
        int digits = 0;
        while(ip[pos] >= '0' && ip[pos] <= '9') {
            int num = ip[pos] - '0';
            value = value * 10 + num;
            pos++;
            digits++;
            if (digits > 3 || value > 255) {
                return -1;
            }
        }
        if (digits == 0) {
             return -1;
        }
        nums[part] = value;
        res = (res << 8) | value;
        if(part < 3) {
            if(ip[pos] != '.') {
                return -1;
            }
            pos++;
        } else {
            if (ip[pos] != '\0') {
                return -1;
            }
        }
    }
    print_array(nums, 4);
    *out = res;
    return 0;
}

void u32_to_binary_string(uint32_t ip, char bits[33]) {
    for (int i = 31; i >= 0; i--) {
        bits[31 - i] = ((ip >> i) & 1) ? '1' : '0';

        // consider binary of 10.10.10.10 which is 00001010 00001010 00001010 00001010
        // bit 31 is 0                             ^
        // we right shift ip >> 31 times which will give us 00000000 00000000 00000000 00000000 and we will do AND operation with 1
        // right shift many we discard rightmost bits
    }
    bits[32] = '\0';
}

int main() {
    // validate ip address
    char ipv4[] = "10.10.10.10";
    char ipv6[] = "2001:0db8:85a3:0000:0000:8a2e:0370:7334";
    printf("length of ipv4 address: %lu\n", strlen(ipv4));
    printf("length of ipv6 address: %lu\n", strlen(ipv6));
    printf("%d\n", validate_ip_address(ipv4));
    printf("%s\n", validIPAddress(ipv4));
    printf("%s\n", validIPAddress(ipv6));

    // defang ip address
    printf("%s\n", defang_ip_address(ipv4));

    // find network address
    uint32_t ip;
    int prefix_len;
    parse_ipv4(ipv4, &ip);
    prefix_len = 24;
    uint32_t mask = prefix_to_mask(prefix_len);
    uint32_t network = ip & mask;
    printf("IP Address in Binary: ");
    print_binary_uint32(ip);
    printf("\n");
    printf("IP Address: ");
    print_ipv4(ip);
    printf("\n");
    printf("Prefix Length: /%d\n", prefix_len);
    printf("Subnet Mask: ");
    print_ipv4(mask);
    printf("\n");
    printf("Network Address: ");
    print_ipv4(network);
    printf("\n");

    // IP address string to binary
    // Binary datatype is uint_32t
    uint32_t out_bin;
    char ip2[] = "172.198.202.100"; 
    if (ip_address_string_to_binary(ip2, &out_bin) == 0) {
        char bits[33];
        printf("Hex: 0x%08X\n", ip);
        u32_to_binary_string(ip, bits);
        printf("Binary: %s\n", bits);
    } else {
        printf("Invalid IP address\n");
    }
    return 0;
}