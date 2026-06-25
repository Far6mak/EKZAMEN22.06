#pragma once

#include <string>
#include "Category.h"

using namespace std;

inline string categoryToString(Category category)
{
    switch (category)
    {
    case Category::Food:
        return "Producti";

    case Category::Transport:
        return "Transport";

    case Category::Entertainment:
        return "Razvlechenia";

    case Category::Shopping:
        return "Pokupki";

    case Category::Utilities:
        return "Komunalnie plateji";

    default:
        return "Drugoe";
    }
}