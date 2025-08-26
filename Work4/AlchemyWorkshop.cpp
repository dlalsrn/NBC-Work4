#include "AlchemyWorkshop.h"
using namespace std;

AlchemyWorkshop::AlchemyWorkshop() {}

PotionRecipe* AlchemyWorkshop::addRecipe(const string name, const vector<string> ingredients)
{
	return recipeManager.addRecipe(name, ingredients);
}

const vector<PotionRecipe>& AlchemyWorkshop::getAllRecipes()
{
	return recipeManager.getAllRecipes();
}

PotionRecipe* AlchemyWorkshop::findRecipeByName(string name)
{
	return recipeManager.findRecipeByName(name);
}

vector<PotionRecipe> AlchemyWorkshop::findRecipeByIngredient(string ingredient)
{
	return recipeManager.findRecipeByIngredient(ingredient);
}

void AlchemyWorkshop::initializeStock(const string potionName)
{
	stockManager.initializeStock(potionName);
}

bool AlchemyWorkshop::dispensePotion(const string potionName)
{
	return stockManager.dispensePotion(potionName);
}

bool AlchemyWorkshop::returnPotion(string potionName)
{
	return stockManager.returnPotion(potionName);
}

int AlchemyWorkshop::getStock(string potionName)
{
	return stockManager.getStock(potionName);
}