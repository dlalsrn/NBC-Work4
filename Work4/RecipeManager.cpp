#include "RecipeManager.h"
#include <iostream>
using namespace std;

RecipeManager::RecipeManager() {}

PotionRecipe* RecipeManager::addRecipe(string name, vector<string> ingredients)
{
	recipes.emplace_back(name, ingredients);
	return &recipes.back();
}

PotionRecipe* RecipeManager::findRecipeByName(string name) // 이름에 해당하는 포션 검색
{
	for (PotionRecipe& potionRecipe : recipes)
	{
		if (potionRecipe.potionName == name)
		{
			return &potionRecipe;
		}
	}

	return nullptr; // 빈 객체 return
}

vector<PotionRecipe> RecipeManager::findRecipeByIngredient(string ingredient) // 해당 재료가 사용된 모든 포션 검색
{
	vector<PotionRecipe> answer;

	for (PotionRecipe& potionRecipe : recipes)
	{
		for (string& ingr : potionRecipe.ingredients)
		{
			if (ingr == ingredient) // 재료 이름이 같다면
			{
				answer.push_back(potionRecipe);
				break;
			}
		}
	}

	return answer;
}

const vector<PotionRecipe>& RecipeManager::getAllRecipes() // 모든 레시피 출력 메서드
{
	return recipes;
}