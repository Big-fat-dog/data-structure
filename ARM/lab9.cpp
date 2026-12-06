#include <cstdint>

#define NOINLINE __attribute__((noinline))

struct Config {
    int version;
    int user_id;
    int permissions;
    uint32_t flags;
    int status;
};

enum Flags : uint32_t {
    ENABLED = 1u << 0,
    ADMIN   = 1u << 1,
    DEBUG   = 1u << 5
};

extern "C" NOINLINE
int validate_config(const Config* config) {
    if (config == nullptr)
        return 0;

    if (config->version < 2)
        return 0;

    if (!(config->flags & ENABLED))
        return 0;

    if (config->flags & ADMIN) {
        if (config->user_id < 100)
            return 0;
    } else {
        if (config->user_id <= 0)
            return 0;
    }

    if (config->status != 3)
        return 0;

    return 1;
}

extern "C" NOINLINE
void enable_admin(Config* config) {
    if (config == nullptr)
        return;

    config->flags |= ADMIN;
}

extern "C" NOINLINE
int is_debug_enabled(const Config* config) {
    if (config == nullptr)
        return 0;

    return (config->flags & DEBUG) != 0;
}