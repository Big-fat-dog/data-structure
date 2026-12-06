#include <cstdint>

#define NOINLINE __attribute__((noinline))

class Processor {
public:
    virtual int process(int value) {
        return value + 10;
    }

    virtual int getType() {
        return 1;
    }

    virtual ~Processor() {}
};

class FastProcessor : public Processor {
public:
    int process(int value) override {
        return value * 3;
    }

    int getType() override {
        return 2;
    }

    virtual int extra(int value) {
        return value + 100;
    }
};

class SafeProcessor : public Processor {
public:
    int process(int value) override {
        return value - 5;
    }

    int getType() override {
        return 3;
    }
};

extern "C" NOINLINE
int execute(Processor* processor, int value) {
    if (processor == nullptr)
        return -1;

    int result = processor->process(value);
    int type = processor->getType();

    return result + type;
}

extern "C" NOINLINE
int execute_fast(int value) {
    FastProcessor processor;
    return execute(&processor, value);
}

extern "C" NOINLINE
int execute_safe(int value) {
    SafeProcessor processor;
    return execute(&processor, value);
}