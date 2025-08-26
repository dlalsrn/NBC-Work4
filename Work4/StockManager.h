#pragma once
#include <map>
#include <string>

class StockManager
{
private:
	std::map<std::string, int> potionStock;
	const int MAX_STOCK = 3;

public:
	StockManager();
	void initializeStock(std::string potionName); // 포션 개수 초기화
	bool dispensePotion(std::string potionName); // 물약 이름으로 재고 확인 후 지급 및 결과 return
	// returnPotion은 과제에 나와있는 구조도와 별개로 main에서의 예외처리를 위해 반환형을 void -> bool로 변경.
	bool returnPotion(std::string potionName); // 공병 반환 (현 시점에서는 그냥 potion + 1)
	int getStock(std::string potionName) const; // 현재 남은 포션 수 return
};