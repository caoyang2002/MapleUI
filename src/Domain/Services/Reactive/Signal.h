// ============================================================================
// src/Domain/Services/Reactive/Signal.h - 修复 Computed 依赖追踪
// ============================================================================
#pragma once
#include <functional>
#include <memory>
#include <vector>
#include <mutex>
#include <iostream>

namespace MapleUI::Domain::Services::Reactive {

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void notify() = 0;
    virtual void* getId() const = 0;
};

template<typename T>
class Signal {
private:
    T value_;
    std::vector<std::weak_ptr<IObserver>> observers_;
    std::vector<std::function<void(const T&)>> watchers_;
    mutable std::mutex mutex_;

    void notifyObservers() {
        // 🔧 修复：先收集需要通知的对象，然后在锁外调用，避免死锁
        std::vector<std::shared_ptr<IObserver>> activeObservers;
        std::vector<std::function<void(const T&)>> activeWatchers;
        T currentValue;

        {
            std::lock_guard lock(mutex_);

            // 清理过期的 observer
            observers_.erase(
                std::remove_if(observers_.begin(), observers_.end(),
                    [](const auto& weak) { return weak.expired(); }),
                observers_.end()
            );

            // 收集活跃的 observer
            for (auto& weak : observers_) {
                if (auto obs = weak.lock()) {
                    activeObservers.push_back(obs);
                }
            }

            // 复制 watchers
            activeWatchers = watchers_;
            currentValue = value_;
        }

        // 🔧 在锁外调用 observer 和 watcher，避免死锁
        std::cout << "  📢 Notifying " << activeObservers.size()
                  << " observers and " << activeWatchers.size() << " watchers" << std::endl;

        for (auto& obs : activeObservers) {
            obs->notify();
        }

        for (auto& watcher : activeWatchers) {
            watcher(currentValue);
        }
    }

public:
    explicit Signal(T initial = T{}) : value_(std::move(initial)) {}

    const T& get() const {
        std::lock_guard lock(mutex_);
        return value_;
    }

    void set(T newValue) {
        bool changed = false;
        {
            std::lock_guard lock(mutex_);
            if constexpr (requires { value_ != newValue; }) {
                if (value_ != newValue) {
                    value_ = std::move(newValue);
                    changed = true;
                }
            } else {
                value_ = std::move(newValue);
                changed = true;
            }
        }

        if (changed) {
            notifyObservers();
        }
    }

    template<typename F>
    void update(F&& fn) {
        {
            std::lock_guard lock(mutex_);
            fn(value_);
        }
        notifyObservers();
    }

    void addObserver(std::shared_ptr<IObserver> observer) {
        std::lock_guard lock(mutex_);
        observers_.push_back(observer);
        std::cout << "  🔗 Observer added to Signal (total: " << observers_.size() << ")" << std::endl;
    }

    void watch(std::function<void(const T&)> watcher) {
        std::lock_guard lock(mutex_);
        watchers_.push_back(std::move(watcher));
    }

    Signal& operator=(const T& newValue) {
        set(newValue);
        return *this;
    }

    operator const T&() const { return get(); }
};

template<typename T>
class Computed : public IObserver, public std::enable_shared_from_this<Computed<T>> {
private:
    std::function<T()> computation_;
    T cachedValue_;
    bool dirty_ = true;
    std::vector<std::function<void(const T&)>> watchers_;
    mutable std::mutex mutex_;

public:
    explicit Computed(std::function<T()> computation)
        : computation_(std::move(computation)) {
        recompute();
    }

    void notify() override {
        std::cout << "  🔔 Computed::notify() called" << std::endl;
        dirty_ = true;

        std::cout << "  🔄 Recomputing value..." << std::endl;
        recompute();
        std::cout << "  ✅ Recompute done, new value computed" << std::endl;

        std::lock_guard lock(mutex_);
        std::cout << "  📢 Notifying " << watchers_.size() << " watchers" << std::endl;

        size_t i = 0;
        for (auto& watcher : watchers_) {
            std::cout << "    📣 Calling watcher " << i++ << "..." << std::endl;
            watcher(cachedValue_);
            std::cout << "    ✅ Watcher " << (i-1) << " done" << std::endl;
        }

        std::cout << "  ✅ All watchers notified" << std::endl;
    }

    void* getId() const override {
        return const_cast<Computed*>(this);
    }

    const T& get() const {
        if (dirty_) {
            const_cast<Computed*>(this)->recompute();
        }
        return cachedValue_;
    }

    void watch(std::function<void(const T&)> watcher) {
        std::lock_guard lock(mutex_);
        watchers_.push_back(std::move(watcher));
        std::cout << "  👀 Watcher added to Computed (total: " << watchers_.size() << ")" << std::endl;
    }

private:
    void recompute() {
        cachedValue_ = computation_();
        dirty_ = false;
    }
};

template<typename T>
auto signal(T initial = T{}) {
    return std::make_shared<Signal<T>>(std::move(initial));
}

// 🔧 关键修复：computed 函数需要追踪依赖
template<typename T, typename F>
auto computed(F&& fn) {
    auto comp = std::make_shared<Computed<T>>(std::forward<F>(fn));
    std::cout << "✨ Created Computed" << std::endl;
    return comp;
}

// 🔧 新增：手动连接 Computed 到 Signal 的辅助函数
template<typename T, typename ComputedT>
void connectComputed(
    std::shared_ptr<Signal<T>> signal,
    std::shared_ptr<Computed<ComputedT>> computed
) {
    signal->addObserver(computed);
    std::cout << "🔗 Connected Computed to Signal" << std::endl;
}

} // namespace MapleUI::Domain::Services::Reactive
