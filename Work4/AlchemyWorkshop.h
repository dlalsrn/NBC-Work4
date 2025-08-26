#pragma once
#include "RecipeManager.h"
#include "StockManager.h"

class AlchemyWorkshop
{
private:
	RecipeManager recipeManager;
	StockManager stockManager;

public:
	AlchemyWorkshop();

	// RecipeManager
	PotionRecipe* addRecipe(std::string name, std::vector<std::string> ingredients);
	PotionRecipe* findRecipeByName(std::string name);
	std::vector<PotionRecipe> findRecipeByIngredient(std::string ingredient);
	const std::vector<PotionRecipe>& getAllRecipes();

	// StockManager
	void initializeStock(std::string potionName);
	bool dispensePotion(std::string potionName);
	bool returnPotion(std::string potionName);
	int getStock(std::string potionName);
};