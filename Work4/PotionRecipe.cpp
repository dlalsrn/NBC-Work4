#include "PotionRecipe.h"
using namespace std;

PotionRecipe::PotionRecipe(const string name, const vector<string> ingredients) :
	potionName(name),
	ingredients(ingredients)
{}
