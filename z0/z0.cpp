#include <iostream>
#include "Box.h"
#include "Container.h"
using namespace std;


using namespace MyNamespace;

void demoBoxFunctions()
{

    Box boxes[] = {
        Box(10, 20, 30, 1.5, 100),
        Box(15, 25, 35, 2.0, 200),
        Box(5, 10, 15, 0.5, 50),
        Box(12, 18, 24, 1.2, 150)
    };
    int size = 4;

     cout << "Коробки:\n";
    for (int i = 0; i < size; ++i)
         cout << "  " << boxes[i] << '\n';

     cout << "Суммарная стоимость: " << totalValue(boxes, size) << " коп.\n";

    int limit = 200;
     cout << "Сумма длины+ширины+высоты <= " << limit << "? "
        << (totalDimensionsLessOrEqual(boxes, size, limit) ? "да" : "нет") << '\n';

    long long maxVol = 5000;
     cout << "Макс. вес среди коробок объёмом <= " << maxVol << " см³: "
        << maxWeightForVolume(boxes, size, maxVol) << " кг\n";

     cout << "Можно ли вложить все коробки друг в друга? "
        << (canNestAll(boxes, size) ? "да" : "нет") << '\n';

    Box boxA(1, 2, 3, 4.5, 6);
    Box boxB(1, 2, 3, 4.5, 6);
     cout << "boxA == boxB? " << (boxA == boxB ? "да" : "нет") << '\n';
}

void demoContainer()
{
     cout << "\n";

    Container cont(100, 100, 100, 10.0);

    try
    {
        int idx1 = cont.addBox(Box(10, 20, 30, 2.5, 500));
         cout << "Добавлена коробка под индексом " << idx1 << '\n';

        int idx2 = cont.addBox(Box(15, 25, 35, 3.0, 700));
         cout << "Добавлена коробка под индексом " << idx2 << '\n';

        cont.addBox(Box(50, 50, 50, 5.0, 1000)); 
    }
    catch (const ContainerException& e)
    {
         cout << "Ошибка: " << e.what() << '\n';
    }

     cout << "Количество коробок: " << cont.getBoxCount() << '\n';
     cout << "Общий вес: " << cont.getTotalWeight() << " кг\n";
     cout << "Общая стоимость: " << cont.getTotalValue() << " коп.\n";

    if (cont.getBoxCount() > 0)
    {
        Box& b = cont[0];
         cout << "Первая коробка: " << b << '\n';
        b.setValue(999); 
         cout << "После изменения стоимости: " << cont[0] << '\n';
    }

    try
    {
        cont.removeBox(0);
         cout << "Удалена коробка с индексом 0\n";
    }
    catch (const ContainerException& e)
    {
         cout << "Ошибка удаления: " << e.what() << '\n';
    }

     cout << "Содержимое контейнера:\n" << cont << '\n';
}

int main()
{
    setlocale(LC_ALL, "ru"); 
    demoBoxFunctions();
    demoContainer();
    return 0;
}