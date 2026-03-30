#include "ClsLoginScreen.h"
int main()
{
	while (true)
	{
		if (!ClsLoginScreen::LoginScreen())
		{
			break;
		}
	}

	system("pause>0");
	return 0;
}