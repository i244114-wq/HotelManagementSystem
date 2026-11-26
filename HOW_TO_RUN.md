# How to Run the Hotel Program (and put it on GitHub)

Pick **one** way to run it: **A (WSL Ubuntu)**, **B (plain Windows)** or **C (Mac)**. Then do **Part 2** to put it on GitHub.

> Tip: type each command exactly as shown and press **Enter** after each line.

---

## Part 1 - Run the program

### A. WSL Ubuntu terminal (recommended)

**First time only - install the compiler:**
```
sudo apt update
sudo apt install -y build-essential unzip
```
(It asks for your Ubuntu password. Nothing shows while you type - that is normal.)

**Copy the project into Ubuntu** (if the zip is in your Windows Downloads folder):
```
cd ~
cp /mnt/c/Users/YOUR_WINDOWS_NAME/Downloads/HotelManagementSystem.zip .
unzip HotelManagementSystem.zip
cd HotelManagementSystem
```
Don't know YOUR_WINDOWS_NAME? Type `ls /mnt/c/Users/` to see it.

**Start the program:**
```
sh build_and_run.sh
```

**Next time** (no need to build again):
```
cd ~/HotelManagementSystem
./hotel
```

### B. Plain Windows (no WSL)

1. Install the compiler: go to **https://www.msys2.org/**, download and run the installer (keep clicking Next, leave "Run MSYS2 now" ticked).
2. In the window that opens, paste this and press Enter, then press Enter again and type **Y**:
   ```
   pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
   ```
3. Click Start, search **environment variables**, open **"Edit environment variables for your account"**, select **Path**, click **Edit**, click **New**, type `C:\msys64\ucrt64\bin`, then **OK** and **OK**.
4. Unzip the project (right-click the zip, choose **Extract All**).
5. Open the folder and **double-click `build_and_run.bat`**.

### C. Mac

1. Open **Terminal** and run `xcode-select --install`, then click **Install**.
2. Unzip the project, then in Terminal type `cd ` (with a space), drag the folder into the window, and press Enter.
3. Run `sh build_and_run.sh`

### Using the program

- Type a **number** and press **Enter**. `0` means **Back** (or **Exit**).
- Sample rooms and guests are already loaded. Try:
  - `1` then `1` - see all rooms
  - `6` then `3`, type `Lobby`, then `Pool` - shortest route
  - `10` then `2` then `y` - watch the tree balance itself
- Typed something wrong? It just asks again.
- Nothing is saved: every start gives the same fresh sample hotel.

---

## Part 2 - Put it on GitHub

Only **one** group member needs to do this.

### Step 1 - Add your names
Open `README.md` and replace `_Member 1_` and `_xxxx_` with real names and roll numbers.
- In WSL: `nano README.md`, edit, then **Ctrl+O**, **Enter**, **Ctrl+X** to save and exit.
- In Windows: right-click README.md, open with **Notepad**, edit, save.

### Step 2 - Make an empty repository
1. Sign up / log in at **https://github.com**
2. Click **+** (top right), then **New repository**
3. Name: `HotelManagementSystem`, choose **Public**
4. Do **not** tick "Add a README file"
5. Click **Create repository**

### Step 3 - Upload (choose ONE)

**Easiest - drag and drop in the browser:**
1. On the new repository page, click **"uploading an existing file"**.
2. Open the project folder in Windows (from WSL you can type `explorer.exe .` to open it).
3. Select everything inside (**Ctrl+A**) and drag it into the browser.
   Do not upload `hotel` or `hotel.exe` (that is the built program, not code).
4. Click **Commit changes**.

**Or - from the WSL terminal:**
```
sudo apt install -y git gh
gh auth login
```
Choose **GitHub.com**, **HTTPS**, **Yes**, **Login with a web browser**, and enter the code it shows at https://github.com/login/device. Then:
```
cd ~/HotelManagementSystem
git config --global user.name "Your Name"
git config --global user.email "you@example.com"
git init
git add .
git commit -m "Hotel management system"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/HotelManagementSystem.git
git push -u origin main
```

### Step 4 - Check the link
Open a private/incognito browser window and paste `https://github.com/YOUR-USERNAME/HotelManagementSystem`. If you can see the files without logging in, **submit that link**.

### Step 5 - Make the zip to submit
Delete `hotel` / `hotel.exe` if it is there, then zip the folder:
- **WSL:**
  ```
  cd ~
  sudo apt install -y zip
  rm -f HotelManagementSystem/hotel
  zip -r HotelManagementSystem.zip HotelManagementSystem -x "*/.git/*"
  cp HotelManagementSystem.zip /mnt/c/Users/YOUR_WINDOWS_NAME/Desktop/
  ```
  The zip is now on your Windows Desktop.
- **Windows:** right-click the folder, **Compress to ZIP file** (or **Send to > Compressed folder**).

Deadline: **November 29, 2026**.

---

## If something goes wrong

| Problem | Fix |
| --- | --- |
| `g++: command not found` (WSL) | Run `sudo apt install -y build-essential` |
| `'g++' is not recognized` (Windows) | Redo Part 1-B step 3, then close and reopen the window |
| `No such file or directory` when copying the zip | Check the name with `ls /mnt/c/Users/YOUR_WINDOWS_NAME/Downloads` |
| `Permission denied` | Type `sh build_and_run.sh` (with `sh` in front) |
| The .bat window closes instantly | Open Command Prompt in the folder and type `build_and_run.bat` to read the error |
| Antivirus blocks `hotel.exe` | False alarm on a new program; allow it |
| Push says `rejected ... fetch first` | You ticked "Add a README". On a brand-new repo run `git push -u origin main --force` |
| Teacher can't open the link | Repo is Private: **Settings** > **Danger Zone** > **Change visibility** > **Public** |
