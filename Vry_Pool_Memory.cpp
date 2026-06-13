#include "Vry_Pool_Memory.hpp"
#include <algorithm>
#include <iostream>

namespace Vry {

    Vry_Pool_Memory::Vry_Pool_Memory(size_t object_size, size_t object_alignment, size_t capacity)
        : m_object_alignment(object_alignment), m_capacity(capacity), m_free_list(nullptr) {
        
        // التأكد من أن حجم البلوك لا يقل عن حجم الـ Node (مؤشر بـ 8 بايت في أنظمة 64-bit)
        // وضبط الحجم ليتوافق مع الـ Alignment المطلوب
        size_t chunk_size = std::max(object_size, sizeof(Node));
        size_t remainder = chunk_size % m_object_alignment;
        if (remainder != 0) {
            chunk_size += (m_object_alignment - remainder);
        }
        m_object_size = chunk_size;

        // حجز الذاكرة الإجمالية للـ Pool بالكامل
        size_t total_size = m_object_size * m_capacity;
        m_buffer = new (std::nothrow) uint8_t[total_size];

        if (!m_buffer) {
            std::cerr << "[VRY KERNEL ERROR] Failed to allocate Pool Memory!\n";
            return;
        }

        // تهيئة الـ Free List: ربط كل البلوكات ببعضها في البداية
        clear();
    }

    Vry_Pool_Memory::~Vry_Pool_Memory() {
        delete[] m_buffer;
    }

    void Vry_Pool_Memory::clear() {
        // ربط كل البلوكات ببعضها كقائمة متصلة (Linked List) من البلوكات الفارغة
        m_free_list = reinterpret_cast<Node*>(m_buffer);
        Node* current = m_free_list;

        for (size_t i = 0; i < m_capacity - 1; ++i) {
            uint8_t* next_address = reinterpret_cast<uint8_t*>(current) + m_object_size;
            current->next = reinterpret_cast<Node*>(next_address);
            current = current->next;
        }
        
        // آخر كائن يشير إلى null
        current->next = nullptr;
    }

    void* Vry_Pool_Memory::allocate() {
        if (m_free_list == nullptr) {
            std::cerr << "[VRY KERNEL ERROR] Pool Allocator is Full!\n";
            return nullptr; // انتهت مساحة الـ Pool
        }

        // اقتطاع البلوك الأول المتاح من الـ Free List بـ O(1)
        Node* node = m_free_list;
        m_free_list = m_free_list->next;

        // تحويل المؤشر إلى ذاكرة خام جاهزة للاستخدام
        return reinterpret_cast<void*>(node);
    }

    void Vry_Pool_Memory::free(void* ptr) {
        if (!ptr) return;

        // إعادة البلوك المسترجع إلى مقدمة الـ Free List بـ O(1)
        Node* node = reinterpret_cast<Node*>(ptr);
        node->next = m_free_list;
        m_free_list = node;
    }
}