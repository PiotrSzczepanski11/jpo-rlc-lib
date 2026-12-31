#pragma once
#include "Element.hpp"
#include <stdexcept>
#include <cmath>

namespace ps {
    class PassiveElement : public Element{
    protected:
        double m_value;

        bool isEqualValue(const PassiveElement& other) const {
            return m_value == other.m_value;
        }

    public:
        PassiveElement() {
            m_value = (1.0);
        }

        PassiveElement(double value) {
            setValue(value);
        }

        double getValue() const {
            return m_value;
        }

        void setValue(double value) {
        if (value <= 0) {
            throw std::invalid_argument("The value of the element must be positive.");
        }
        m_value = value;
        }

    };
}