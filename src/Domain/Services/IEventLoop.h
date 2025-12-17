

// src/Domain/Services/IEventLoop.h
#pragma once
#include <functional>

namespace MapleUI::Domain::Services {

class IEventLoop {
public:
    virtual ~IEventLoop() = default;

    virtual void run() = 0;
    virtual void stop() = 0;
    virtual bool isRunning() const = 0;

    virtual void runOnMainThread(std::function<void()> task) = 0;
};

} // namespace MapleUI::Domain::Services
