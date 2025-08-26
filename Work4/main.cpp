#include <iostream>
#include <vector>
#include <string>
#include "AlchemyWorkshop.h"
using namespace std;

int main()
{
	AlchemyWorkshop myWorkshop;

	while (true)
	{
		cout << "연금술 공방 관리 시스템" << '\n';
		cout << "1. 레시피 추가" << '\n';
		cout << "2. 모든 레시피 출력" << '\n';
		cout << "3. 이름으로 레시피 검색" << '\n';
		cout << "4. 재료로 레시피 검색" << '\n';
		cout << "5. 포션 지급" << '\n';
		cout << "6. 포션 반환" << '\n';
		cout << "7. 포션 재고 확인" << '\n';
		cout << "8. 종료" << '\n';
		cout << "선택: ";

		int choice;
		cin >> choice;
		
		cout << '\n';

		if (cin.fail())
		{
			cout << "잘못된 입력입니다. 숫자를 입력해주세요." << '\n';
			cin.clear();
			cin.ignore(10000, '\n');
			continue;
		}

		if (choice == 1)  //레시피 추가
		{
			string name;
			cout << "추가할 물약 이름: ";
			cin.ignore(10000, '\n');
			getline(cin, name);

			// 여러 재료를 입력받기 위한 로직
			vector<string> ingredients_input;
			string ingredient;
			cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << '\n';

			while (true)
			{
				cout << "재료 입력: ";
				getline(cin, ingredient);

				// 사용자가 '끝'을 입력하면 재료 입력 종료
				if (ingredient == "끝")
				{
					break;
				}
				ingredients_input.push_back(ingredient);
			}

			// 입력받은 재료가 하나 이상 있을 때만 레시피 추가
			if (!ingredients_input.empty())
			{
				PotionRecipe* newPotion = myWorkshop.addRecipe(name, ingredients_input);
				cout << ">> 새로운 레시피 '" << newPotion->potionName << "'이(가) 추가되었습니다." << '\n';

				// 포션 초기 개수 초기화
				myWorkshop.initializeStock(newPotion->potionName);
			}
			else
			{
				cout << "\n>> 재료가 입력되지 않아 레시피 추가를 취소합니다." << '\n';
			}

		}
		else if (choice == 2) // 레시피 출력
		{
			const vector<PotionRecipe>& recipes = myWorkshop.getAllRecipes();

			if (recipes.empty())
			{
				cout << "아직 등록된 레시피가 없습니다." << '\n';
				continue;
			}

			cout << "--- [ 전체 레시피 목록 ] ---" << '\n';
			for (size_t i = 0; i < recipes.size(); ++i)
			{
				cout << "- 물약 이름: " << recipes[i].potionName << '\n';
				cout << "  > 필요 재료: ";

				// 재료 목록을 순회하며 출력
				for (size_t j = 0; j < recipes[i].ingredients.size(); ++j)
				{
					cout << recipes[i].ingredients[j];
					// 마지막 재료가 아니면 쉼표로 구분
					if (j < recipes[i].ingredients.size() - 1)
					{
						cout << ", ";
					}
				}
				cout << '\n';
			}
			cout << "---------------------------\n";
		}
		else if (choice == 3) // 이름으로 레시피 검색
		{
			string name;
			cout << "검색할 물약 이름: ";
			cin.ignore(10000, '\n');
			getline(cin, name);


			PotionRecipe* potion = myWorkshop.findRecipeByName(name);
			if (potion != nullptr) // 빈 객체가 아니면
			{
				cout << ">> 필요 재료: ";

				// 재료 목록을 순회하며 출력
				for (size_t j = 0; j < potion->ingredients.size(); ++j)
				{
					cout << potion->ingredients[j];
					// 마지막 재료가 아니면 쉼표로 구분
					if (j < potion->ingredients.size() - 1)
					{
						cout << ", ";
					}
				}
				cout << '\n';
			}
			else
			{
				cout << ">> 해당 이름의 레시피가 없습니다.\n";
			}
		}
		else if (choice == 4) // 재료로 레시피 검색
		{
			string ingredient;
			cout << "검색할 재료 입력: ";
			cin.ignore(10000, '\n');
			getline(cin, ingredient);

			vector<PotionRecipe> results = myWorkshop.findRecipeByIngredient(ingredient);
			if (!results.empty())
			{
				cout << "--- [" << ingredient << "]이(가) 들어간 전체 레시피 목록 ---\n";

				for (size_t i = 0; i < results.size(); ++i)
				{
					cout << "- 물약 이름: " << results[i].potionName << '\n';
					cout << "  > 필요 재료: ";

					// 재료 목록을 순회하며 출력
					for (size_t j = 0; j < results[i].ingredients.size(); ++j)
					{
						cout << results[i].ingredients[j];
						// 마지막 재료가 아니면 쉼표로 구분
						if (j < results[i].ingredients.size() - 1)
						{
							cout << ", ";
						}
					}
					cout << '\n';
				}
				cout << "---------------------------\n";
			}
			else
			{
				cout << ">> 해당 재료가 포함된 레시피가 없습니다.\n";
			}
		}
		else if (choice == 5) // 포션 지급
		{
			string name;
			cout << "지급할 물약 이름: ";
			cin.ignore(10000, '\n');
			getline(cin, name);

			PotionRecipe* potion = myWorkshop.findRecipeByName(name);
			if (potion != nullptr) // 존재하는 레시피의 물약이라면
			{
				if (myWorkshop.dispensePotion(name)) // 남은 포션이 있다면
				{
					cout << name << "이(가) 1개 지급되었습니다.\n";
					cout << name << "의 남은 재고: " << myWorkshop.getStock(name) << "개입니다.\n";
				}
				else
				{
					cout << name << "의 재고가 없습니다.\n";
				}
			}
			else
			{
				cout << name << "은(는) 존재하지 않는 레시피입니다.\n";
			}
		}
		else if (choice == 6) // 포션 반환
		{
			string name;
			cout << "반환할 물약 이름: ";
			cin.ignore(10000, '\n');
			getline(cin, name);

			PotionRecipe* potion = myWorkshop.findRecipeByName(name);
			if (potion != nullptr) // 존재하는 레시피의 물약이라면
			{
				if (myWorkshop.returnPotion(name)) // 반환 가능
				{
					cout << name << "이 1개 반환되었습니다.\n";
					cout << name << "의 남은 재고: " << myWorkshop.getStock(name) << "개입니다.\n";
				}
				else // 재고가 꽉 차서 반환이 불가능
				{
					cout << name << "의 재고가 꽉 찼습니다.\n";
				}
			}
			else
			{
				cout << name << "은(는) 존재하지 않는 레시피입니다.\n";
			}
		}
		else if (choice == 7) // 포션 재고 확인
		{
			string name;
			cout << "재고를 확인할 물약 이름: ";
			cin.ignore(10000, '\n');
			getline(cin, name);

			PotionRecipe* potion = myWorkshop.findRecipeByName(name);
			if (potion != nullptr) // 존재하는 레시피의 물약이라면
			{
				cout << name << "의 남은 재고: " << myWorkshop.getStock(name) << "개입니다.\n";
			}
			else
			{
				cout << name << "은(는) 존재하지 않는 레시피입니다.\n";
			}
		}
		else if (choice == 8)
		{
			cout << "공방 문을 닫습니다..." << '\n';
			break;

		}
		else
		{
			cout << "잘못된 선택입니다. 다시 시도하세요." << '\n';
		}

		cout << '\n';
	}

	return 0;
}