#pragma once

#include "cgp/cgp.hpp"
#include "../cloth/cloth.hpp"

void collision_entre_tissus(std::vector<cloth_structure*> const& tissus, float distance_min);
