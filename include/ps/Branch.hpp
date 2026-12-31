#pragma once
#include <vector>
#include <stdexcept>
#include "Element.hpp"
#include <cmath>
#include <complex>
#include <cstddef>
#include <memory>

namespace ps {

    enum class ConnectionType{
        Series, Parallel
    };

    class Branch : public Element {
    private:
        ConnectionType m_connection_type;
        std::vector<std::shared_ptr<const Element>> m_elements_collection;
    public:
        Branch() {
            m_connection_type = ConnectionType::Series;
        }
        
        Branch(ConnectionType con_type, std::shared_ptr<const Element> el1, std::shared_ptr<const Element> el2) {
            if (el1 == nullptr){
                throw std::invalid_argument("the pointer 'el1' is empty");
            }
            if (el2 == nullptr){
                throw std::invalid_argument("the pointer 'el2' is empty");
            }

            m_connection_type = con_type;
            m_elements_collection.push_back(el1);
            m_elements_collection.push_back(el2);
        }

        bool is_empty() const{
            return m_elements_collection.empty();
        }

        std::size_t size() const{
            return m_elements_collection.size();
        }

        void add_element(std::shared_ptr<const Element> el){
            if (el == nullptr){
                throw std::invalid_argument("the pointer is empty");
            }
            m_elements_collection.push_back(std::move(el));
        }

        std::complex<double> impedance(double frequency) const override{
            if (is_empty()){
                throw std::invalid_argument("the branch is empty");
            }
            if (m_connection_type == ConnectionType::Series){
                std::complex<double> total{0,0};
                for (const auto& el : m_elements_collection){
                    if (el == nullptr){
                        throw std::invalid_argument("Null element in branch");
                    }
                    total += el->impedance(frequency);
                }
                return total;
            }else if (m_connection_type == ConnectionType::Parallel){
                std::complex<double> admittance_sum{0,0};
                for (const auto& el : m_elements_collection){
                    if (el == nullptr){
                        throw std::invalid_argument("Null element in branch");
                    }
                    std::complex<double> z = el->impedance(frequency);
                    if (z == std::complex<double>{0, 0}) {
                        throw std::invalid_argument("Zero impedance in parallel branch");
                    }
                    admittance_sum += std::complex<double>{1, 0} / z;
                }
                if (admittance_sum == std::complex<double>{0, 0}) {
                    throw std::invalid_argument("Zero admittance sum");
                }
                return (std::complex<double>{1,0} / admittance_sum);
            }else{
                throw std::invalid_argument("Unknown connection");
            }
        }

        double magnitude(double frequency) const override{ 
            return std::abs(impedance(frequency));
        }

        bool equals(const Element& other) const override{
            const auto* other_branch = dynamic_cast<const Branch*>(&other);
            if (other_branch == nullptr){
                return false;
            }
            if (m_connection_type != other_branch->m_connection_type) {
                return false;
            }
            if (m_elements_collection.size() != other_branch->m_elements_collection.size()) {
                return false;
            }
            for (std::size_t i = 0; i < m_elements_collection.size(); ++i) {
                const auto first_el = m_elements_collection[i];
                const auto second_el = other_branch->m_elements_collection[i];
                if (first_el == second_el) {
                    continue;
                }
                if (first_el == nullptr || second_el == nullptr) {
                    return false;
                }
                if (!(first_el->equals(*second_el))) {
                    return false;
                }
            }
            return true;
        }

        std::unique_ptr<Element> clone() const override {
            return std::make_unique<Branch>(*this);
        }
    };

    inline Branch operator+(const Element& el1, const Element& el2) {
        return Branch(
            ConnectionType::Series, 
            std::shared_ptr<const Element>(el1.clone()),
            std::shared_ptr<const Element>(el2.clone()));
    }

    inline Branch operator|(const Element& el1, const Element& el2) {
        return Branch(
            ConnectionType::Parallel, 
            std::shared_ptr<const Element>(el1.clone()),
            std::shared_ptr<const Element>(el2.clone()));
    }
}