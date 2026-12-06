
#include <cstdint>

#define NOINLINE __attribute__((noinline))

class Logger {
public:
    virtual int log(int value) {
        return value + 1;
    }

    virtual ~Logger() {}
};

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

class SmartProcessor : public Logger, public Processor {
public:
    int log(int value) override {
        return value + 100;
    }

    int process(int value) override {
        return value * 3;
    }

    int getType() override {
        return 7;
    }

    virtual int extra(int value) {
        return value - 2;
    }

    int fatdog(int a){
        return 1;
    }
};

// 通过 Logger* 调用
extern "C" NOINLINE
int call_logger(Logger* p, int x) {
    if (!p) return -1;
    return p->log(x);
}

// 通过 Processor* 调用
extern "C" NOINLINE
int call_processor(Processor* p, int x) {
    if (!p) return -1;

    int a = p->process(x);
    int b = p->getType();
    return a + b ;
}

// 观察两个基类指针的地址
extern "C" NOINLINE
uintptr_t logger_addr(SmartProcessor* p) {
    return reinterpret_cast<uintptr_t>(
        static_cast<Logger*>(p)
    );
}

extern "C" NOINLINE
uintptr_t processor_addr(SmartProcessor* p) {
    return reinterpret_cast<uintptr_t>(
        static_cast<Processor*>(p)
    );
}

// 总入口
extern "C" NOINLINE
int run_smart(int x) {
    SmartProcessor obj;

    Logger* logger = &obj;
    Processor* processor = &obj;

    int a = call_logger(logger, x);
    int b = call_processor(processor, x);

    return a + b;
}
