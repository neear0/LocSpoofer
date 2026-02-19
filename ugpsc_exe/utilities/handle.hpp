#pragma once
#include <windows.h>
#include <utility>

namespace spoofer
{
    class c_unique_handle
    {
    public:
        c_unique_handle() noexcept = default;

        explicit c_unique_handle(HANDLE handle) noexcept
            : handle_(handle)
        {
        }

        ~c_unique_handle()
        {
            reset();
        }

        c_unique_handle(const c_unique_handle&) = delete;
        c_unique_handle& operator=(const c_unique_handle&) = delete;

        c_unique_handle(c_unique_handle&& other) noexcept
            : handle_(std::exchange(other.handle_, nullptr))
        {
        }

        c_unique_handle& operator=(c_unique_handle&& other) noexcept
        {
            if (this != &other)
            {
                reset();
                handle_ = std::exchange(other.handle_, nullptr);
            }
            return *this;
        }

        HANDLE get() const noexcept { return handle_; }

        explicit operator bool() const noexcept
        {
            return handle_ && handle_ != INVALID_HANDLE_VALUE;
        }

        void reset(HANDLE new_handle = nullptr) noexcept
        {
            if (*this)
                CloseHandle(handle_);
            handle_ = new_handle;
        }

    private:
        HANDLE handle_ = nullptr;
    };
}