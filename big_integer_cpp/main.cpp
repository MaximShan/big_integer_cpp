#include <iostream>
#include <vector>
using namespace std;

class big_integer {
private:
	vector<int> digit;
	
public:
	big_integer(const string& str) {
		for (int i = str.size() - 1; i >= 0; i--) {
			digit.push_back(str[i ] - '0');
		}
	}
	big_integer(const vector<int>& v) {
		digit = v;
	}
	friend ostream& operator<<(ostream& os, const big_integer& obj) {
		for (auto it = obj.digit.rbegin(); it != obj.digit.rend(); ++it) {
			os << *it;
		}
		return os;
	}
	big_integer operator+(const big_integer& add) const {
		vector<int> result;
		int carry = 0;
		int max_size = max(this->digit.size(), add.digit.size());
		for (int i = 0; i < max_size; ++i) {
			int a_digit = (i < this->digit.size()) ? this->digit[i] : 0;
			int b_digit = (i < add.digit.size()) ? add.digit[i] : 0;
			int sum = a_digit + b_digit + carry;
			result.push_back(sum % 10);
			carry = sum / 10;
		}
		if (carry != 0) result.push_back(carry);
		return big_integer(result);
	}
	big_integer operator*(const int& mul) const {
		vector<int> result;
		int carry = 0;
		int max_size = this->digit.size();
		for (int i = 0; i < max_size; ++i) {
			int a_digit = this->digit[i];
			int sum = a_digit * mul + carry;
			result.push_back(sum % 10);
			carry = sum / 10;
		}
		if (carry != 0) result.push_back(carry);
		return big_integer(result);
	}
};
int main() {
	auto number1 = big_integer("114575");
	auto number2 = big_integer("78524");
	auto result = number1 + number2;
	std::cout << result << endl; // 193099
	auto result_2 = number1 * 3;
	std::cout << result_2 << endl;
	return 0;
}