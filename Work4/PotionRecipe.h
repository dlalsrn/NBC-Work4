#pragma once
#include <string>
#include <vector>
class PotionRecipe
{
public:
	std::string potionName;
	std::vector<std::string> ingredients;

	// 생성자: 이름과 재료 목록을 받아 초기화
	PotionRecipe(const std::string name, const std::vector<std::string> ingredients);
};