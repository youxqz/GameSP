#pragma once

namespace Game {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Threading;
	using namespace System::Collections::Generic;

	public ref class Spichki : public System::Windows::Forms::Form
	{

	private:
		System::Windows::Forms::Button^ start_game;
		System::Windows::Forms::Button^ btnRules;
		System::Windows::Forms::Label^ lblMatchesLeft;
		System::Windows::Forms::Label^ lblStatus;
		System::Windows::Forms::Label^ lblTitle;
		System::Windows::Forms::Label^ lblMatchesCount;
		System::Windows::Forms::NumericUpDown^ numericMatches;
		System::Windows::Forms::Label^ lblMinTake;
		System::Windows::Forms::NumericUpDown^ numericMinTake;
		System::Windows::Forms::Label^ lblMaxTake;
		System::Windows::Forms::NumericUpDown^ numericMaxTake;
		System::Windows::Forms::FlowLayoutPanel^ flowButtons;
		System::Windows::Forms::Timer^ computerTimer;
		System::Windows::Forms::PictureBox^ pictureMatches;
		System::Windows::Forms::ToolTip^ toolTip;

		List<System::Windows::Forms::Button^>^ takeButtons;

		int totalMatches;
		int initialMatches;
		bool playerTurn;
		bool GameActive;
		Random^ random;

		int minTake;
		int maxTake;

	public:
		Spichki(void)
		{
			InitializeComponent();
			random = gcnew Random();
			takeButtons = gcnew List<System::Windows::Forms::Button^>();
			computerTimer = gcnew System::Windows::Forms::Timer();
			computerTimer->Interval = 500;
			computerTimer->Tick += gcnew System::EventHandler(this, &Spichki::computerTimer_Tick);
			InitializeGame();
		}

	protected:
		~Spichki()
		{
			if (components) delete components;
		}

	private:
		int MinInt(int a, int b) {
			return (a < b) ? a : b;
		}

		void computerTimer_Tick(System::Object^ sender, System::EventArgs^ e) {
			computerTimer->Stop();
		}

		void InitializeGame() {
			GameActive = false;
			numericMatches->Value = 100;
			numericMinTake->Value = 5;
			numericMaxTake->Value = 15;

			minTake = 5;
			maxTake = 15;
			totalMatches = 100;
			initialMatches = 100;

			CreateTakeButtons();
			UpdateButtonsState(false);
			start_game->Enabled = true;
			UpdateMatchImage();

			lblMatchesLeft->Text = L"Осталось спичек: " + totalMatches.ToString();
			lblStatus->Text = L"Настройте правила (мин/макс взятие) и нажмите 'Начать игру'";
		}

		void ShowRules() {
			Form^ rulesForm = gcnew Form();
			rulesForm->Text = L"Правила игры 'Спички'";
			rulesForm->Size = System::Drawing::Size(450, 400);
			rulesForm->StartPosition = FormStartPosition::CenterParent;
			rulesForm->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			rulesForm->MaximizeBox = false;
			rulesForm->MinimizeBox = false;
			rulesForm->BackColor = System::Drawing::Color::LightYellow;

			RichTextBox^ txtRules = gcnew RichTextBox();
			txtRules->Location = System::Drawing::Point(10, 10);
			txtRules->Size = System::Drawing::Size(410, 310);
			txtRules->ReadOnly = true;
			txtRules->BackColor = System::Drawing::Color::LightYellow;
			txtRules->BorderStyle = System::Windows::Forms::BorderStyle::None;
			txtRules->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));

			// Текст правил
			txtRules->Text = 
				L"═══════════════════════════════════════════════\n" +
				L"              ПРАВИЛА ИГРЫ 'СПИЧКИ'\n" +
				L"═══════════════════════════════════════════════\n\n" +
				L"📌 ОСНОВНЫЕ ПРАВИЛА:\n" +
				L"───────────────────────────────────────────────\n" +
				L"• На столе лежит определенное количество спичек.\n" +
				L"• Игроки по очереди берут спички из кучки.\n" +
				L"• За один ход можно взять от МИНИМУМ до МАКСИМУМ спичек.\n" +
				L"• Кто берет ПОСЛЕДНЮЮ спичку - ПРОИГРЫВАЕТ!\n\n" +
				
				L"🎮 НАСТРОЙКИ ИГРЫ:\n" +
				L"───────────────────────────────────────────────\n" +
				L"• Всего спичек: от 10 до 500\n" +
				L"• Минимальное взятие: от 1 до 50\n" +
				L"• Максимальное взятие: от мин. до 50\n\n" +
				
				L"💡 СТРАТЕГИЯ ПОБЕДЫ:\n" +
				L"───────────────────────────────────────────────\n" +
				L"• Старайтесь оставлять противнику количество спичек,\n" +
				L"  которое на 1 больше кратного (мин+макс).\n" +
				L"• Например: при мин=5 и макс=15, выгодно оставлять\n" +
				L"  1, 21, 41, 61, 81... спичек.\n" +
				L"• Если не можете оставить такое количество, берите\n" +
				L"  столько, чтобы оставить в диапазоне от мин до макс.\n\n" +
				
				L"🖱️ УПРАВЛЕНИЕ:\n" +
				L"───────────────────────────────────────────────\n" +
				L"• Настройте параметры игры.\n" +
				L"• Нажмите 'Начать игру'.\n" +
				L"• Берите спички кнопками или кликом по картинке.\n" +
				L"• Кто возьмет последнюю спичку - проигрывает!\n\n" +
				
				L"🎲 ПОСЛЕДОВАТЕЛЬНОСТЬ:\n" +
				L"───────────────────────────────────────────────\n" +
				L"• Первый ход определяется случайно.\n" +
				L"• Игрок и компьютер ходят по очереди.\n" +
				L"• Компьютер использует оптимальную стратегию.\n\n" +
				
				L"═══════════════════════════════════════════════\n" +
				L"              ЖЕЛАЕМ ПРИЯТНОЙ ИГРЫ!\n" +
				L"═══════════════════════════════════════════════";

			txtRules->Select(0, 0);
			txtRules->SelectionFont = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
			txtRules->SelectionColor = Color::DarkRed;
			
			txtRules->Select(txtRules->Text->IndexOf(L"📌 ОСНОВНЫЕ ПРАВИЛА:"), 0);
			txtRules->SelectionFont = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
			txtRules->SelectionColor = Color::DarkBlue;

			txtRules->Select(txtRules->Text->IndexOf(L"🎮 НАСТРОЙКИ ИГРЫ:"), 0);
			txtRules->SelectionFont = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
			txtRules->SelectionColor = Color::DarkGreen;

			txtRules->Select(txtRules->Text->IndexOf(L"💡 СТРАТЕГИЯ ПОБЕДЫ:"), 0);
			txtRules->SelectionFont = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
			txtRules->SelectionColor = Color::DarkOrange;

			txtRules->Select(txtRules->Text->IndexOf(L"🖱️ УПРАВЛЕНИЕ:"), 0);
			txtRules->SelectionFont = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
			txtRules->SelectionColor = Color::Purple;

			Button^ btnClose = gcnew Button();
			btnClose->Text = L"Закрыть";
			btnClose->Location = System::Drawing::Point(170, 330);
			btnClose->Size = System::Drawing::Size(100, 30);
			btnClose->BackColor = System::Drawing::Color::LightBlue;
			btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold));
			btnClose->DialogResult = System::Windows::Forms::DialogResult::OK;
			
			rulesForm->Controls->Add(txtRules);
			rulesForm->Controls->Add(btnClose);
			rulesForm->ShowDialog();
			
			delete rulesForm;
		}

		void CreateTakeButtons() {
			for each(Button ^ btn in takeButtons) {
				flowButtons->Controls->Remove(btn);
				delete btn;
			}
			takeButtons->Clear();
			for (int i = minTake; i <= maxTake; i++) {
				Button^ btn = gcnew Button();
				btn->Text = i.ToString();
				btn->Size = System::Drawing::Size(60, 35);
				btn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
				btn->Enabled = false;
				btn->Tag = i;
				btn->Click += gcnew System::EventHandler(this, &Spichki::btnTake_Click);
				takeButtons->Add(btn);
				flowButtons->Controls->Add(btn);
			}
		}

		void UpdateButtonsState(bool enabled) {
			if (!enabled) {
				for each(Button ^ btn in takeButtons) {
					btn->Enabled = false;
				}
				return;
			}

			for each(Button ^ btn in takeButtons) {
				int takeValue = safe_cast<int>(btn->Tag);
				btn->Enabled = (takeValue <= totalMatches);
			}
		}

		bool CanMakeMove() {
			for (int move = minTake; move <= maxTake && move <= totalMatches; move++) {
				return true;
			}
			return false;
		}

		void CheckGameOverDueToNoMoves() {
			if (!GameActive) return;
			if (!CanMakeMove()) {
				if (playerTurn) {
					GameOver(L"У вас нет доступных ходов! Вы ПРОИГРАЛИ!");
				}
				else {
					GameOver(L"У компьютера нет доступных ходов! ВЫ ПОБЕДИЛИ!");
				}
			}
		}

		void DrawMatches(Graphics^ g, int count, int width, int height) {
			g->Clear(Color::LightBlue);
			
	
			g->FillRectangle(gcnew SolidBrush(Color::SaddleBrown), 20, height - 80, width - 40, 60);
			g->FillRectangle(gcnew SolidBrush(Color::Peru), 25, height - 75, width - 50, 50);
			int displayCount = MinInt(count / 2, 50);
			
			if (count > 0) {
				for (int i = 0; i < displayCount; i++) {
					int x = 30 + (i % 12) * 12;
					int y = height - 85 - (i / 12) * 15;
					
					g->FillRectangle(gcnew SolidBrush(Color::FromArgb(210, 180, 140)), x, y, 8, 45);
					g->FillEllipse(gcnew SolidBrush(Color::FromArgb(200, 50, 50)), x - 2, y + 38, 12, 10);
				}
			}
			
			if (count > 0 && count < 20) {
				g->DrawString(L"✖", gcnew System::Drawing::Font(L"Segoe UI", 48, FontStyle::Bold), 
					gcnew SolidBrush(Color::DarkRed), width / 2 - 30, height / 2 - 30);
			}
			
			String^ text = String::Format(L"{0}", count);
			g->DrawString(text, gcnew System::Drawing::Font(L"Segoe UI", 14, FontStyle::Bold), 
				gcnew SolidBrush(Color::DarkBlue), width / 2 - 15, 10);
		}

		void UpdateMatchImage() {
			if (!pictureMatches) return;
			
			Bitmap^ bmp = gcnew Bitmap(pictureMatches->Width, pictureMatches->Height);
			Graphics^ g = Graphics::FromImage(bmp);
			
			DrawMatches(g, totalMatches, pictureMatches->Width, pictureMatches->Height);
			
			delete g;
			
			if (pictureMatches->Image) {
				delete pictureMatches->Image;
			}
			
			pictureMatches->Image = bmp;
			if (toolTip) {
				if (GameActive && playerTurn && totalMatches > 0) {
					toolTip->SetToolTip(pictureMatches, 
						String::Format(L"Осталось {0} спичек\nНажмите, чтобы взять от {1} до {2} спичек", 
						totalMatches, minTake, MinInt(maxTake, totalMatches)));
				}
				else if (!GameActive) {
					toolTip->SetToolTip(pictureMatches, L"Игра неактивна. Нажмите 'Начать игру'");
				}
				else if (!playerTurn) {
					toolTip->SetToolTip(pictureMatches, L"Сейчас ход компьютера...");
				}
				else {
					toolTip->SetToolTip(pictureMatches, String::Format(L"Осталось {0} спичек", totalMatches));
				}
			}
		}

		void StartNewGame() {
			initialMatches = (int)numericMatches->Value;
			minTake = (int)numericMinTake->Value;
			maxTake = (int)numericMaxTake->Value;
			
			if (initialMatches < minTake) {
				MessageBox::Show(L"Количество спичек должно быть больше или равно минимальному взятию!", L"Ошибка!");
				return;
			}

			if (minTake < 1 || maxTake < minTake) {
				MessageBox::Show(L"Некорректные значения мин/макс взятия!", L"Ошибка!");
				return;
			}

			totalMatches = initialMatches;
			GameActive = true;
			CreateTakeButtons();
			int firstMove = random->Next(0, 2);
			playerTurn = (firstMove == 0);

			UpdateButtonsState(true);
			start_game->Enabled = false;
			numericMatches->Enabled = false;
			numericMinTake->Enabled = false;
			numericMaxTake->Enabled = false;

			lblMatchesLeft->Text = L"Осталось спичек: " + totalMatches.ToString();
			UpdateMatchImage();
			UpdateStatus();
			CheckGameOverDueToNoMoves();
			
			if (!GameActive) return;

			if (!playerTurn) {
				lblStatus->Text = L"Компьютер ходит первым...";
				this->Refresh();
				Application::DoEvents();
				System::Threading::Thread::Sleep(1000);
				ComputerTurn();
			}
		}

		void UpdateStatus() {
			if (!GameActive) {
				lblStatus->Text = L"Игра окончена. Нажмите 'Начать игру'";
				return;
			}

			if (playerTurn) {
				if (totalMatches < minTake) {
					lblStatus->Text = String::Format(L"Осталось {0} спичек, а нужно взять минимум {1}! Вы не можете ходить и ПРОИГРЫВАЕТЕ!", totalMatches, minTake);
				}
				else {
					lblStatus->Text = String::Format(L"Ваш ход! (можно взять от {0} до {1} спичек, кто возьмёт последнюю - проиграл)", minTake, MinInt(maxTake, totalMatches));
				}
			}
			else {
				lblStatus->Text = L"Ход компьютера...";
			}
		}

		int EvaluateMove(int move, int total, int minT, int maxT) {
			int step = minT + maxT;
			int remaining = total - move;

			if (remaining == 0) return -1000;
			if (remaining == 1) return 1000;
			if (remaining % step == 1) return 500;
			if (remaining < minT && remaining > 0) return 800;
			if (remaining <= maxT && remaining >= minT) return -100;
			return 0;
		}

		int GetBestMove() {
			if (totalMatches <= 0) return 0;

			List<int>^ possibleMoves = gcnew List<int>();
			for (int move = minTake; move <= maxTake && move <= totalMatches; move++) {
				possibleMoves->Add(move);
			}

			if (possibleMoves->Count == 0) {
				return 0;
			}

			int bestMove = possibleMoves[0];
			int bestScore = EvaluateMove(bestMove, totalMatches, minTake, maxTake);

			for (int i = 1; i < possibleMoves->Count; i++) {
				int currentMove = possibleMoves[i];
				int currentScore = EvaluateMove(currentMove, totalMatches, minTake, maxTake);

				if (currentScore > bestScore) {
					bestScore = currentScore;
					bestMove = currentMove;
				}
			}

			if (totalMatches <= maxTake && totalMatches >= minTake) {
				if (totalMatches - 1 >= minTake) {
					return totalMatches - 1;
				}
				else {
					return totalMatches;
				}
			}

			if (bestMove < minTake) bestMove = minTake;
			if (bestMove > maxTake) bestMove = maxTake;
			if (bestMove > totalMatches) bestMove = totalMatches;
			if (bestMove < 1) bestMove = 1;

			return bestMove;
		}

		void ComputerTurn() {
			if (!GameActive || playerTurn) return;

			if (!CanMakeMove()) {
				CheckGameOverDueToNoMoves();
				return;
			}
			
			int take = GetBestMove();

			if (take == 0) {
				CheckGameOverDueToNoMoves();
				return;
			}

			lblStatus->Text = L"Компьютер взял " + take.ToString() + L" спичек...";
			this->Refresh();
			Application::DoEvents();

			System::Threading::Thread::Sleep(100);

			totalMatches -= take;
			lblMatchesLeft->Text = L"Осталось спичек: " + totalMatches.ToString();
			UpdateMatchImage();
			this->Refresh();
			Application::DoEvents();

			if (totalMatches == 0) {
				GameOver(L"Компьютер взял последнюю спичку! ВЫ ПОБЕДИЛИ!");
				return;
			}

			playerTurn = true;
			UpdateButtonsState(true);
			UpdateStatus();
			CheckGameOverDueToNoMoves();

			this->Refresh();
			Application::DoEvents();
		}

		void PlayerTake(int count) {
			if (!GameActive || !playerTurn) return;
			
			if (!CanMakeMove()) {
				CheckGameOverDueToNoMoves();
				return;
			}

			if (count < minTake || count > maxTake) {
				MessageBox::Show(String::Format(L"Можно взять от {0} до {1} спичек!", minTake, maxTake), L"Ошибка");
				return;
			}
			
			if (count > totalMatches) {
				MessageBox::Show(L"Нельзя взять больше, чем осталось спичек!", L"Ошибка");
				return;
			}

			totalMatches -= count;
			lblMatchesLeft->Text = L"Осталось спичек: " + totalMatches.ToString();
			lblStatus->Text = L"Вы взяли " + count.ToString() + L" спичек";
			UpdateMatchImage();
			this->Refresh();
			Application::DoEvents();

			System::Threading::Thread::Sleep(500);

			if (totalMatches == 0) {
				GameOver(L"Вы взяли последнюю спичку! Вы ПРОИГРАЛИ!");
				return;
			}

			playerTurn = false;
			UpdateStatus();
			this->Refresh();
			Application::DoEvents();
			System::Threading::Thread::Sleep(500);

			ComputerTurn();
		}

		void GameOver(String^ message) {
			GameActive = false;
			playerTurn = false;

			MessageBox::Show(message, L"Игра окончена");
			lblStatus->Text = message;

			UpdateButtonsState(false);
			start_game->Enabled = true;
			numericMatches->Enabled = true;
			numericMinTake->Enabled = true;
			numericMaxTake->Enabled = true;
			UpdateMatchImage();
		}

		System::Void pictureMatches_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!GameActive || !playerTurn) {
				if (!GameActive) {
					MessageBox::Show(L"Игра не активна. Нажмите 'Начать игру'", L"Информация");
				}
				else if (!playerTurn) {
					MessageBox::Show(L"Сейчас ход компьютера!", L"Информация");
				}
				return;
			}
			
			if (totalMatches < minTake) {
				MessageBox::Show(String::Format(L"Осталось всего {0} спичек, а нужно взять минимум {1}! Вы не можете ходить.", totalMatches, minTake), L"Нет доступных ходов");
				CheckGameOverDueToNoMoves();
				return;
			}
			
			// Создаем диалог выбора количества спичек
			Form^ takeDialog = gcnew Form();
			takeDialog->Text = L"Сколько спичек взять?";
			takeDialog->Size = System::Drawing::Size(250, 150);
			takeDialog->StartPosition = FormStartPosition::CenterParent;
			takeDialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			takeDialog->MaximizeBox = false;
			takeDialog->MinimizeBox = false;
			
			NumericUpDown^ numTake = gcnew NumericUpDown();
			numTake->Minimum = minTake;
			numTake->Maximum = MinInt(maxTake, totalMatches);
			numTake->Value = minTake;
			numTake->Location = System::Drawing::Point(50, 20);
			numTake->Size = System::Drawing::Size(120, 20);
			
			Button^ btnOk = gcnew Button();
			btnOk->Text = L"Взять";
			btnOk->Location = System::Drawing::Point(50, 60);
			btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			
			Button^ btnCancel = gcnew Button();
			btnCancel->Text = L"Отмена";
			btnCancel->Location = System::Drawing::Point(130, 60);
			btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			
			takeDialog->Controls->Add(numTake);
			takeDialog->Controls->Add(btnOk);
			takeDialog->Controls->Add(btnCancel);
			
			if (takeDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
				PlayerTake((int)numTake->Value);
			}
			
			delete takeDialog;
		}

	public:
		System::Void start_game_Click(System::Object^ sender, System::EventArgs^ e) {
			StartNewGame();
		}

		System::Void btnRules_Click(System::Object^ sender, System::EventArgs^ e) {
			ShowRules();
		}

		System::Void btnTake_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!GameActive || !playerTurn) return;

			Button^ clickedButton = safe_cast<Button^>(sender);
			int takeValue = safe_cast<int>(clickedButton->Tag);
			PlayerTake(takeValue);
		}

		System::Void numericMinTake_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
			if ((int)numericMinTake->Value > (int)numericMaxTake->Value) {
				numericMaxTake->Value = numericMinTake->Value;
			}
		}

		System::Void numericMaxTake_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
			if ((int)numericMaxTake->Value < (int)numericMinTake->Value) {
				numericMinTake->Value = numericMaxTake->Value;
			}
		}

	private:
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(Spichki::typeid));
			this->start_game = (gcnew System::Windows::Forms::Button());
			this->btnRules = (gcnew System::Windows::Forms::Button());
			this->lblMatchesLeft = (gcnew System::Windows::Forms::Label());
			this->lblStatus = (gcnew System::Windows::Forms::Label());
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->lblMatchesCount = (gcnew System::Windows::Forms::Label());
			this->numericMatches = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblMinTake = (gcnew System::Windows::Forms::Label());
			this->numericMinTake = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblMaxTake = (gcnew System::Windows::Forms::Label());
			this->numericMaxTake = (gcnew System::Windows::Forms::NumericUpDown());
			this->flowButtons = (gcnew System::Windows::Forms::FlowLayoutPanel());
			this->pictureMatches = (gcnew System::Windows::Forms::PictureBox());
			this->toolTip = (gcnew System::Windows::Forms::ToolTip());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericMatches))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericMinTake))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericMaxTake))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureMatches))->BeginInit();
			this->SuspendLayout();
			// 
			// start_game
			// 
			this->start_game->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			this->start_game->Location = System::Drawing::Point(350, 400);
			this->start_game->Name = L"start_game";
			this->start_game->Size = System::Drawing::Size(120, 40);
			this->start_game->TabIndex = 3;
			this->start_game->Text = L"Начать игру";
			this->start_game->UseVisualStyleBackColor = true;
			this->start_game->Click += gcnew System::EventHandler(this, &Spichki::start_game_Click);
			// 
			// btnRules
			// 
			this->btnRules->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			this->btnRules->Location = System::Drawing::Point(30, 400);
			this->btnRules->Name = L"btnRules";
			this->btnRules->Size = System::Drawing::Size(100, 40);
			this->btnRules->TabIndex = 15;
			this->btnRules->Text = L"📖 Правила";
			this->btnRules->UseVisualStyleBackColor = true;
			this->btnRules->Click += gcnew System::EventHandler(this, &Spichki::btnRules_Click);
			// 
			// lblMatchesLeft
			// 
			this->lblMatchesLeft->AutoSize = true;
			this->lblMatchesLeft->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Bold));
			this->lblMatchesLeft->Location = System::Drawing::Point(250, 120);
			this->lblMatchesLeft->Name = L"lblMatchesLeft";
			this->lblMatchesLeft->Size = System::Drawing::Size(202, 24);
			this->lblMatchesLeft->TabIndex = 7;
			this->lblMatchesLeft->Text = L"Осталось спичек: 0";
			// 
			// lblStatus
			// 
			this->lblStatus->AutoSize = true;
			this->lblStatus->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			this->lblStatus->Location = System::Drawing::Point(30, 450);
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->Size = System::Drawing::Size(301, 17);
			this->lblStatus->TabIndex = 8;
			this->lblStatus->Text = L"Настройте правила и нажмите \'Начать игру\'";
			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold));
			this->lblTitle->Location = System::Drawing::Point(180, 10);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(174, 29);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"Игра Спички";
			// 
			// lblMatchesCount
			// 
			this->lblMatchesCount->AutoSize = true;
			this->lblMatchesCount->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			this->lblMatchesCount->Location = System::Drawing::Point(30, 55);
			this->lblMatchesCount->Name = L"lblMatchesCount";
			this->lblMatchesCount->Size = System::Drawing::Size(99, 17);
			this->lblMatchesCount->TabIndex = 1;
			this->lblMatchesCount->Text = L"Всего спичек:";
			// 
			// numericMatches
			// 
			this->numericMatches->Location = System::Drawing::Point(150, 52);
			this->numericMatches->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 500, 0, 0, 0 });
			this->numericMatches->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10, 0, 0, 0 });
			this->numericMatches->Name = L"numericMatches";
			this->numericMatches->Size = System::Drawing::Size(80, 20);
			this->numericMatches->TabIndex = 2;
			this->numericMatches->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100, 0, 0, 0 });
			// 
			// lblMinTake
			// 
			this->lblMinTake->AutoSize = true;
			this->lblMinTake->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			this->lblMinTake->Location = System::Drawing::Point(30, 80);
			this->lblMinTake->Name = L"lblMinTake";
			this->lblMinTake->Size = System::Drawing::Size(92, 17);
			this->lblMinTake->TabIndex = 9;
			this->lblMinTake->Text = L"Мин. взятие:";
			// 
			// numericMinTake
			// 
			this->numericMinTake->Location = System::Drawing::Point(150, 78);
			this->numericMinTake->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 50, 0, 0, 0 });
			this->numericMinTake->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->numericMinTake->Name = L"numericMinTake";
			this->numericMinTake->Size = System::Drawing::Size(80, 20);
			this->numericMinTake->TabIndex = 10;
			this->numericMinTake->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5, 0, 0, 0 });
			this->numericMinTake->ValueChanged += gcnew System::EventHandler(this, &Spichki::numericMinTake_ValueChanged);
			// 
			// lblMaxTake
			// 
			this->lblMaxTake->AutoSize = true;
			this->lblMaxTake->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			this->lblMaxTake->Location = System::Drawing::Point(240, 80);
			this->lblMaxTake->Name = L"lblMaxTake";
			this->lblMaxTake->Size = System::Drawing::Size(98, 17);
			this->lblMaxTake->TabIndex = 11;
			this->lblMaxTake->Text = L"Макс. взятие:";
			// 
			// numericMaxTake
			// 
			this->numericMaxTake->Location = System::Drawing::Point(350, 78);
			this->numericMaxTake->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 50, 0, 0, 0 });
			this->numericMaxTake->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->numericMaxTake->Name = L"numericMaxTake";
			this->numericMaxTake->Size = System::Drawing::Size(80, 20);
			this->numericMaxTake->TabIndex = 12;
			this->numericMaxTake->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 15, 0, 0, 0 });
			this->numericMaxTake->ValueChanged += gcnew System::EventHandler(this, &Spichki::numericMaxTake_ValueChanged);
			// 
			// flowButtons
			// 
			this->flowButtons->AutoScroll = true;
			this->flowButtons->Location = System::Drawing::Point(250, 150);
			this->flowButtons->Name = L"flowButtons";
			this->flowButtons->Size = System::Drawing::Size(220, 230);
			this->flowButtons->TabIndex = 13;
			// 
			// pictureMatches
			// 
			this->pictureMatches->BackColor = System::Drawing::Color::LightBlue;
			this->pictureMatches->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pictureMatches->Cursor = System::Windows::Forms::Cursors::Hand;
			this->pictureMatches->Location = System::Drawing::Point(30, 110);
			this->pictureMatches->Name = L"pictureMatches";
			this->pictureMatches->Size = System::Drawing::Size(200, 270);
			this->pictureMatches->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureMatches->TabIndex = 14;
			this->pictureMatches->TabStop = false;
			this->pictureMatches->Click += gcnew System::EventHandler(this, &Spichki::pictureMatches_Click);
			// 
			// Spichki
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::LightBlue;
			this->ClientSize = System::Drawing::Size(500, 500);
			this->Controls->Add(this->btnRules);
			this->Controls->Add(this->pictureMatches);
			this->Controls->Add(this->flowButtons);
			this->Controls->Add(this->numericMaxTake);
			this->Controls->Add(this->lblMaxTake);
			this->Controls->Add(this->numericMinTake);
			this->Controls->Add(this->lblMinTake);
			this->Controls->Add(this->numericMatches);
			this->Controls->Add(this->lblMatchesCount);
			this->Controls->Add(this->lblTitle);
			this->Controls->Add(this->start_game);
			this->Controls->Add(this->lblMatchesLeft);
			this->Controls->Add(this->lblStatus);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"Spichki";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Игра Спички - с настраиваемыми правилами";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericMatches))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericMinTake))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericMaxTake))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureMatches))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	};
}