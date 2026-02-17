#pragma once
#include "Box.h"
#include <vector>
#include <stdexcept>
using namespace std;


namespace MyNamespace
{
    class ContainerException : public exception
    {
    private:
        string message;
    public:
        ContainerException(const string& msg) : message(msg) {}
        const char* what() const noexcept override { return message.c_str(); }
    };

    class Container
    {
    private:
        int length;
        int width;
        int height;
        double maxWeight;
        vector<Box> boxes;

    public:
        Container(int l, int w, int h, double maxW);

        int addBox(const Box& box);                
        void removeBox(int index);                  

        int getBoxCount() const;
        double getTotalWeight() const;
        long long getTotalValue() const;

        Box& getBox(int index);
        const Box& getBox(int index) const;

        Box& operator[](int index);
        const Box& operator[](int index) const;

        friend istream& operator>>(istream& is, Container& container);
        friend ostream& operator<<(ostream& os, const Container& container);
    };
}