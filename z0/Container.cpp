#include "Container.h"
using namespace std;


namespace MyNamespace
{
    Container::Container(int l, int w, int h, double maxW)
        : length(l), width(w), height(h), maxWeight(maxW)
    {
    }

    int Container::addBox(const Box& box)
    {
        double newWeight = getTotalWeight() + box.getWeight();
        if (newWeight > maxWeight)
            throw ContainerException("Weight limit exceeded");

        boxes.push_back(box);
        return static_cast<int>(boxes.size()) - 1;
    }

    void Container::removeBox(int index)
    {
        if (index < 0 || index >= static_cast<int>(boxes.size()))
            throw ContainerException("Index out of range");
        boxes.erase(boxes.begin() + index);
    }

    int Container::getBoxCount() const
    {
        return static_cast<int>(boxes.size());
    }

    double Container::getTotalWeight() const
    {
        double total = 0.0;
        for (const auto& box : boxes)
            total += box.getWeight();
        return total;
    }

    long long Container::getTotalValue() const
    {
        long long total = 0;
        for (const auto& box : boxes)
            total += box.getValue();
        return total;
    }

    Box& Container::getBox(int index)
    {
        if (index < 0 || index >= static_cast<int>(boxes.size()))
            throw ContainerException("Index out of range");
        return boxes[index];
    }

    const Box& Container::getBox(int index) const
    {
        if (index < 0 || index >= static_cast<int>(boxes.size()))
            throw ContainerException("Index out of range");
        return boxes[index];
    }

    Box& Container::operator[](int index)
    {
        return getBox(index);
    }

    const Box& Container::operator[](int index) const
    {
        return getBox(index);
    }

     istream& operator>>( istream& is, Container& container)
    {
        is >> container.length >> container.width >> container.height >> container.maxWeight;
        int count;
        is >> count;
        container.boxes.clear();
        for (int i = 0; i < count; ++i)
        {
            Box box(0, 0, 0, 0.0, 0);
            is >> box;
            container.boxes.push_back(box);
        }
        return is;
    }

     ostream& operator<<( ostream& os, const Container& container)
    {
        os << container.length << ' ' << container.width << ' ' << container.height << ' '
            << container.maxWeight << '\n';
        os << container.boxes.size() << '\n';
        for (const auto& box : container.boxes)
            os << box << '\n';
        return os;
    }
}