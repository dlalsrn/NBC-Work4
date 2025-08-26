#include "StockManager.h"
using namespace std;

StockManager::StockManager() {}

void StockManager::initializeStock(std::string potionName)
{
	potionStock[potionName] = MAX_STOCK;
}

bool StockManager::dispensePotion(std::string potionName)
{
	if (getStock(potionName))
	{
		potionStock[potionName]--;
		return true;
	}
	else
	{
		return false;
	}
}

bool StockManager::returnPotion(std::string potionName)
{
	if (getStock(potionName) < MAX_STOCK)
	{
		potionStock[potionName]++;
		return true; // 반환 완료
	}
	else // 재고가 꽉 찼다면 반환 불가
	{
		return false; // 반환 실패
	}
}

int StockManager::getStock(std::string potionName) const
{
	auto it = potionStock.find(potionName);
	return it == potionStock.end() ? 0 : it->second;
}
