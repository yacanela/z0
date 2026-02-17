#include "Box.h"
#include <algorithm>
#include <vector>
using namespace std;


namespace MyNamespace
{
    Box::Box(int l, int w, int h, double wt, int val)
        : length(l), width(w), height(h), weight(wt), value(val)
    {
    }
    Box::Box() : length(0), width(0), height(0), weight(0.0), value(0) {}

    int Box::getLength() const { return length; }
    int Box::getWidth() const { return width; }
    int Box::getHeight() const { return height; }
    double Box::getWeight() const { return weight; }
    int Box::getValue() const { return value; }
    int Box::getVolume() const {
        return length * width * height;
    }

    void Box::setLength(int l) { length = l; }
    void Box::setWidth(int w) { width = w; }
    void Box::setHeight(int h) { height = h; }
    void Box::setWeight(double wt) { weight = wt; }
    void Box::setValue(int val) { value = val; }

    bool Box::operator==(const Box& other) const
    {
        return length == other.length &&
            width == other.width &&
            height == other.height &&
            weight == other.weight &&
            value == other.value;
    }

     istream& operator>>( istream& is, Box& box)
    {
        is >> box.length >> box.width >> box.height >> box.weight >> box.value;
        return is;
    }

     ostream& operator<<( ostream& os, const Box& box)
    {
        os << box.length << ' ' << box.width << ' ' << box.height << ' '
            << box.weight << ' ' << box.value;
        return os;
    }


    long long totalValue(const Box boxes[], int size)
    {
        long long sum = 0;
        for (int i = 0; i < size; ++i)
            sum += boxes[i].getValue();
        return sum;
    }

    bool totalDimensionsLessOrEqual(const Box boxes[], int size, int limit)
    {
        long long total = 0;
        for (int i = 0; i < size; ++i)
            total += boxes[i].getLength() + boxes[i].getWidth() + boxes[i].getHeight();
        return total <= limit;
    }

    double maxWeightForVolume(const Box boxes[], int size, long long maxV)
    {
        double maxW = 0.0;
        for (int i = 0; i < size; ++i)
        {
            long long volume = static_cast<long long>(boxes[i].getLength()) *
                boxes[i].getWidth() * boxes[i].getHeight();
            if (volume <= maxV && boxes[i].getWeight() > maxW)
                maxW = boxes[i].getWeight();
        }
        return maxW;
    }

    bool canNestAll(const Box boxes[], int size)
    {
        if (size <= 1) return true;

        Box* sorted = new Box[size];
        for (int i = 0; i < size; ++i) {
            sorted[i] = boxes[i];
        }

        for (int i = 0; i < size - 1; ++i) {
            for (int j = 0; j < size - i - 1; ++j) {
                if (sorted[j].getVolume() > sorted[j + 1].getVolume()) {
                    Box temp = sorted[j];
                    sorted[j] = sorted[j + 1];
                    sorted[j + 1] = temp;
                }
            }
        }

        bool result = true;
        for (int i = 0; i < size - 1; ++i) {
            if (!(sorted[i + 1].getLength() > sorted[i].getLength() &&
                sorted[i + 1].getWidth() > sorted[i].getWidth() &&
                sorted[i + 1].getHeight() > sorted[i].getHeight())) {
                result = false;
                break;
            }
        }

        delete[] sorted;
        return result;
    }
}