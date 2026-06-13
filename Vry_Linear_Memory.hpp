#pragma once
#include <cstdint>
#include <cstddef>

namespace Vry {
    class Vry_Linear_Memory {
    private:
        uint8_t* m_buffer;       // المؤشر لبداية الذاكرة المحجوزة
        size_t m_capacity;       // الحجم الإجمالي للأرينا
        size_t m_offset;         // المؤشر الحالي للتخصيص

    public:
        // إنشاء الأرينا بحجم معين (بالبايت)
        Vry_Linear_Memory(size_t total_size);
        ~Vry_Linear_Memory();

        // منع نسخ الأرينا لضمان سلامة الذاكرة
        Vry_Linear_Memory(const Vry_Linear_Memory&) = delete;
        Vry_Linear_Memory& operator=(const Vry_Linear_Memory&) = delete;

        // تخصيص ذاكرة لكائن أو مصفوفة كائنات بدون malloc
        void* allocate(size_t size, size_t alignment = alignof(std::max_align_t));

        // تفريغ الذاكرة بالكامل لمحاذاة الإطارات (Frame Allocator) بـ O(1)
        void reset();

        // جلب معلومات الاستهلاك
        size_t get_used_memory() const { return m_offset; }
        size_t get_capacity() const { return m_capacity; }
    };
}