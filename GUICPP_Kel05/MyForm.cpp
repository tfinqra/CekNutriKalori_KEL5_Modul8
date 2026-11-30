// Tugas Modul 8 - NutriCek | Kelompok 05 | Shift 1
#include "FormNutri.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main()
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew NutriCek::FormNutri());
    return 0;
}

