#include <iostream>
using namespace std;

void setPotion(int count, int* p_HPPotion, int* p_MPPotion) { // 포션 설정 함수
	*p_HPPotion = count;
	*p_MPPotion = count;
}
void addPotion(int count, int* p_HPPotion, int* p_MPPotion) { // 레벨업 시 포션 증가 함수
	*p_HPPotion += count;
	*p_MPPotion += count;
}

int main() {
	int status[9];
	int& hp = status[0] = 0; // 기본값 0으로 초기화
	int& mp = status[1] = 0;
	int& atk = status[2] = 0;
	int& def = status[3] = 0;
	int& level = status[4] = 0;
	int& stren = status[5] = 0;
	int& dexer = status[6] = 0;
	int& intel = status[7] = 0;
	int& exp = status[8] = 0;
	int select = 1; // 선택지 체크용 변수
	int hpPotion;
	int mpPotion;
	

	cout << "HP와 MP를 입력해주세요.(띄어쓰기로 구분, 정수 숫자 51 이상)" << endl;
	cin >> hp >> mp;
	while (hp <= 50 || mp <= 50) {
		cout << "50 이하의 값을 입력하였습니다. HP와 MP는 51 이상이어야 합니다." << endl;
		cout << "HP와 MP를 다시 입력해주세요." << endl;
		cin >> hp >> mp;
	}
	cout << "공격력과 방어력을 입력해주세요.(띄어쓰기로 구분, 정수 숫자 1 이상)" << endl;
	cin >> atk >> def;
	while (atk <= 0 || def <= 0) {
		cout << "0 이하의 값을 입력하였습니다. 공격력과 방어력은 1 이상이어야 합니다." << endl;
		cout << "공격력과 방어력을 다시 입력해주세요." << endl;
		cin >> atk >> def;
	}
	setPotion(5, &hpPotion, &mpPotion);
	cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 5개)" << endl;
	level = 1;
	stren = 10;
	dexer = 10;
	intel = 10;
	cout << "* 초기 레벨은 1, 초기 힘, 민첩성, 지능은 10 입니다." << endl;
	cout << "===============================================" << endl;
	// 좀 더 직관적으로 하기 위해 6번을 레벨업 대신 경험치업으로 변경
	cout << "<스탯 관리 시스템>\n1. HP UP\n2. MP UP\n3. 공격력 UP\n4. 방어력 UP\n5. 현재 능력치\n6. Exp UP\n0. 나가기\n";
	while (select != 0) {
		cout << "번호를 선택해주세요." << endl;
		cin >> select;
		if (cin.fail()) { // 숫자가 아닌 입력을 해서(cin의 fail = select가 0으로 리셋) select가 0으로 바뀌는걸 방지
			cout << "잘못된 입력입니다. 숫자만 입력해주세요." << endl;
			cin.clear(); // cin을 클리어(복구)
			cin.ignore(10000, '\n'); // 입력 버퍼 제거
			select = -1;
			continue;
		}
		switch (select) {
		case 1:
			if (hpPotion > 0) {
				hp += 20;
				hpPotion -= 1;
				cout << "* HP가 20 증가되었습니다. 포션이 1개 차감됩니다." << endl;
				cout << "현재 HP : " << hp << endl;
				cout << "남은 HP 포션 수 : " << hpPotion << endl;
			}
			else {
				cout << "포션이 부족합니다" << endl;
			}
			break;
		case 2:
			if (mpPotion > 0) {
				mp += 20;
				mpPotion -= 1;
				cout << "* MP가 20 증가되었습니다. 포션이 1개 차감됩니다." << endl;
				cout << "현재 MP : " << mp << endl;
				cout << "남은 MP 포션 수 : " << mpPotion << endl;
			}
			else {
				cout << "포션이 부족합니다" << endl;
			}
			break;
		case 3:
			atk *= 2;
			cout << "* 공격력이 2배 증가되었습니다." << endl;
			cout << "현재 공격력 : " << atk << endl;
			break;
		case 4:
			def *= 2;
			cout << "* 방어력이 2배 증가되었습니다." << endl;
			cout << "현재 방어력 : " << def << endl;
			break;
		case 5:
			cout << "* 현재 스테이터스" << endl;
			cout << "레벨 : " << level << ", HP : " << hp << ", MP : " << mp << ", 공격력 : " << atk << ", 방어력 : " << def << endl;
			cout << "힘 : " << stren << ", 민첩성 : " << dexer << ", 지능 : " << intel << endl;
			cout << "보유 HP/MP 포션 수 : " << hpPotion << "/" << mpPotion << endl;
			cout << "현재 경험치 : " << exp << "/6" << endl;
			break;
		case 6:
			cout << "* 경험치 1 획득!" << endl;
			exp++;
			cout << "현재 경험치 : " << exp << "/6" << endl;
			if (exp == 6) {
				cout << "* 레벨 업! 레벨이 1 증가합니다. HP/MP 포션이 1개씩 지급됩니다. 힘, 민첩성, 지능 스탯이 1씩 증가합니다." << endl;
				addPotion(1, &hpPotion, &mpPotion);
				stren++;
				dexer++;
				intel++;
				level++;
				exp = 0;
				cout << "현재 레벨 : " << level << ", 힘 : " << stren << ", 민첩성 : " << dexer << ", 지능 : " << intel << endl;
				cout << "보유 HP/MP 포션 수 : " << hpPotion << "/" << mpPotion << endl;
				cout << "경험치 리셋 : 0/6" << endl;
			}
			break;
		case 0:
			break;
		default:
			cout << "잘못된 입력입니다." << endl;
			cin.ignore();
			break;
		}
	}
	cout << "프로그램을 종료합니다." << endl;
	return 0;
}