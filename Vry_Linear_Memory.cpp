#include "Vry_Linear_Memory.hpp"
#include <iostream>
#include <new> // مخصص فقط لـ placement new إذا لزم الأمر، وليس للـ allocation

namespace Vry {

    Vry_Linear_Memory::Vry_Linear_Memory(size_t total_size) 
        : m_capacity(total_size), m_offset(0) {
        
        // في ألعاب AAA، نستخدم طرق مخصصة لكل منصة (مثل VirtualAlloc في Windows أو mmap في POSIX/Mac)
        // لتخصيص مبدئي، سنقوم بحجز بلوك خام ثابت.
        m_buffer = new (std::nothrow) uint8_t[m_capacity]; 
        if (!m_buffer) {
            std::cerr << "[VRY KERNEL ERROR] Failed to allocate Memory Arena of size: " << m_capacity << " bytes\n";
        }
    }

    Vry_Linear_Memory::~Vry_Linear_Memory() {
        delete[] m_buffer;
    }

    void* Vry_Linear_Memory::allocate(size_t size, size_t alignment) {
        // حساب المحاذاة (Alignment) لضمان توافق الـ CPU وعدم حدوث Crash
        size_t current_address = reinterpret_cast<size_t>(m_buffer) + m_offset;
        size_t padding = (alignment - (current_address % alignment)) % alignment;
        
        if (m_offset + padding + size > m_capacity) {
            std::cerr << "[VRY KERNEL ERROR] Arena Out of Memory!\n";
            return nullptr; // تجاوز الحد المسموح
        }

        m_offset += padding;
        void* ptr = &m_buffer[m_offset];
        m_offset += size;

        return ptr;
    }

    void Vry_Linear_Memory::reset() {
        // ميزة الـ Arena: المسح يتم في خطوة واحدة وبسرعة مذهلة O(1)
        m_offset = 0;
    }
}