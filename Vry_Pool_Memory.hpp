#pragma once
#include <cstdint>
#include <cstddef>

namespace Vry {
    class Vry_Pool_Memory {
    private:
        // هيكل يمثل البلوكات الفارغة في الذاكرة (يقبع داخل البلوك نفسه دون استهلاك مساحة إضافية)
        struct Node {
            Node* next;
        };

        uint8_t* m_buffer;       // بداية الذاكرة المخصصة للـ Pool
        size_t m_object_size;    // حجم الكائن الواحد (محاذى)
        size_t m_object_alignment;// درجة محاذاة الكائن
        size_t m_capacity;       // إجمالي عدد الكائنات التي يستوعبها الـ Pool
        Node* m_free_list;       // مؤشر لأول بلوك فارغ متاح للطلب

    public:
        // بناء الـ Pool وتحديد حجم الكائن والعدد الأقصى
        Vry_Pool_Memory(size_t object_size, size_t object_alignment, size_t capacity);
        ~Vry_Pool_Memory();

        // منع النسخ لضمان سلامة المؤشرات
        Vry_Pool_Memory(const Vry_Pool_Memory&) = delete;
        Vry_Pool_Memory& operator=(const Vry_Pool_Memory&) = delete;

        // طلب مكان لكائن جديد O(1)
        void* allocate();

        // إعادة مكان الكائن الفارغ إلى الـ Pool مباشرة O(1)
        void free(void* ptr);

        // إعادة ضبط الـ Pool بالكامل
        void clear();
    };
}