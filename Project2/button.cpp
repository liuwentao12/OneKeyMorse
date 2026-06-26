#include <iostream>
#include <string>
#include <windows.h>

constexpr int LONG_PRESS_THRESHOLD_MS = 300;
constexpr int SCAN_INTERVAL_MS = 10;

enum class ButtonEvent
{
	NONE,
	SHORT_PRESS,
	LONG_PRESS
};

// TODO:
// 1. 把长按阈值改成可配置参数，不要写死在 update() 里
// 2. 增加按键消抖逻辑，避免真实硬件按键抖动导致误判
// 3. 后续移植到 STM32/ESP32 时，只替换输入读取部分，Button 类尽量保持不变
class Button
{
public:
	Button()
	{
		press_time_ms = 0;
		is_press = false;
	}
	ButtonEvent update(bool level)
	{
		bool press_now = (level == 0);

		if (press_now)
		{
			is_press = true;
			press_time_ms += 10;
		}
		else
		{
			if (is_press)
			{
				ButtonEvent event;
				if (press_time_ms >= LONG_PRESS_THRESHOLD_MS)
				{
					event = ButtonEvent::LONG_PRESS;
				}
				else
				{
					event = ButtonEvent::SHORT_PRESS;
				}
				press_time_ms = 0;
				is_press = false;
				return event;
			}
		}
		return ButtonEvent::NONE;
	}

private:
	int press_time_ms;
	bool is_press;
};

// TODO:
// 1. 当前使用大量 if 判断，后续可以改成 std::map 或 unordered_map
// 2. 增加数字 0-9 的摩斯码支持
// 3. 增加空格、删除、清空等输入控制
// 4. invalid code 当前返回 '?'，后续可以在 UI 中提示错误
char decode_morse(const std::string& code)
{
	if (code == ".-") return 'A';
	if (code == "-...") return 'B';
	if (code == "-.-.") return 'C';
	if (code == "-..") return 'D';
	if (code == ".") return 'E';
	if (code == "..-.") return 'F';
	if (code == "--.") return 'G';
	if (code == "....") return 'H';		
	if (code == "..") return 'I';
	if (code == ".---") return 'J';
	if (code == "-.-") return 'K';
	if (code == ".-..") return 'L';
	if (code == "--") return 'M';
	if (code == "-.") return 'N';
	if (code == "---") return 'O';
	if (code == ".--.") return 'P';
	if (code == "--.-") return 'Q';
	if (code == ".-.") return 'R';
	if (code == "...") return 'S';
	if (code == "-") return 'T';
	if (code == "..-") return 'U';
	if (code == "...-") return 'V';
	if (code == ".--") return 'W';
	if (code == "-..-") return 'X';
	if (code == "-.--") return 'Y';
	if (code == "--..") return 'Z';
		
	return '?';			
}

int main()
{
	Button btn;
	// current_code: 当前正在输入的一个摩斯字符，例如 ".-"
	// output_text: 已经确认翻译出来的文本，例如 "HELLO"
	std::string current_code;
	std::string output_text;
	std::cout << "Press ESC to exit.\n";

	while (true)
	{
		if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
		{                
			break;
		}

		bool space_down = (GetAsyncKeyState(VK_SPACE) & 0x8000);

		bool level = space_down ? 0:1;

		ButtonEvent event = btn.update(level);

		// TODO: 后续改成实时 UI，不再直接零散 cout
		if (event == ButtonEvent::SHORT_PRESS)
		{
			// TODO: 后续改成 render_ui(current_code, output_text)
			std::cout << "."<< std::flush;
			current_code += ".";
		}
		else if (event == ButtonEvent::LONG_PRESS)
		{
			std::cout << "-"<< std::flush;
			current_code += "-";
		}

		if (GetAsyncKeyState(VK_RETURN) & 0x0001)
		{
			if (!current_code.empty())
			{
				char ch = decode_morse(current_code);
				output_text += ch;
				std::cout << "->" << ch << "\n";
				std::cout << "Text:" << output_text << "\n";
				current_code.clear();
			}
		}

	// TODO:
	// 1. 当前只删除 current_code 的最后一位
	// 2. 后续如果 current_code 为空，可以删除 output_text 的最后一个字符
	// 3. 后续刷新 UI 时，要让屏幕上的摩斯码同步变化，而不是只打印新行
		if (GetAsyncKeyState(VK_BACK) & 0x0001)
		{
			if (!current_code.empty())
			{
				current_code.pop_back();
				std::cout << "\n" << current_code << "\n";
			}
		}

		Sleep(SCAN_INTERVAL_MS);
	}
	return 0;
}