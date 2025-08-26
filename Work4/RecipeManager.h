#pragma once
#include "PotionRecipe.h"
#include <string>
#include <vector>

class RecipeManager
{
private:
	std::vector<PotionRecipe> recipes;

public:
	RecipeManager();
	PotionRecipe* addRecipe(std::string name, std::vector<std::string> ingredients); // 레시피 추가
	PotionRecipe* findRecipeByName(std::string name); // 이름으로 레시피 검색
	std::vector<PotionRecipe> findRecipeByIngredient(std::string ingredient); // 재료로 레시피 검색
	const std::vector<PotionRecipe>& getAllRecipes(); // 모든 레시피 출력
};