#include "constraint.hpp"

using namespace cgp;

static size_t hash_pair(int ku, int kv)
{
	return size_t(ku) + 1000 * size_t(kv);
}

void constraint_structure::add_fixed_position(int ku, int kv, cloth_structure const& cloth)
{
	fixed_sample[hash_pair(ku, kv)] = { ku, kv, cloth.position(ku, kv) };
}
