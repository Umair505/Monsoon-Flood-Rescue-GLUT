# একদম নতুনদের জন্য বাংলা গাইড

এই প্রজেক্ট চালানোর জন্য আলাদা করে Code::Blocks configure করতে হবে না। আমরা **MSYS2 UCRT64** ব্যবহার করব। এতে C++ compiler এবং FreeGLUT command দিয়েই install হয়ে যাবে।

## আজ Excel sheet-এ যা লিখবেন

**Project Title:** `2D Monsoon Flood Rescue & Evacuation Simulator`

**Project Idea/Description:**

`An interactive Bangladesh-inspired flood rescue simulation using OpenGL/GLUT. The player controls an animated rescue boat, collects stranded villagers from flooded houses, and transports them to a shelter before rising water or the countdown ends. It includes keyboard and mouse interaction, transformations, collision/proximity detection, rain and water animation, day/night mode, scoring, and win/lose states.`

## কী কী install করবেন

### ধাপ ১ — MSYS2 download

1. Browser-এ <https://www.msys2.org/> খুলুন।
2. `msys2-x86_64-....exe` installer download করুন।
3. Install করার সময় default option পরিবর্তন করবেন না।
4. Installation শেষ হলে Windows Start menu থেকে **MSYS2 UCRT64** খুলবেন।

গুরুত্বপূর্ণ: **MSYS2 MSYS** নয়, নামের মধ্যে **UCRT64** আছে—এমন terminal খুলতে হবে।

### ধাপ ২ — Update

UCRT64 terminal-এ নিচের line paste করে `Enter` দিন:

```bash
pacman -Syu
```

Terminal বন্ধ করতে বললে বন্ধ করে আবার **MSYS2 UCRT64** খুলুন এবং একই command আবার দিন।

### ধাপ ৩ — C++ ও GLUT install

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut git
```

কোনো choice দেখালে default রাখার জন্য `Enter` দিন। `Proceed with installation?` এলে `Y` লিখে `Enter` দিন।

## Project চালানো

1. Download করা ZIP file Extract করুন।
2. Extract করা `Monsoon-Flood-Rescue-GLUT` folder মনে রাখুন।
3. MSYS2 UCRT64 terminal খুলুন।
4. Terminal-এ `cd ` লিখে একটি space দিন।
5. Project folder-টি mouse দিয়ে terminal-এর মধ্যে drag করুন।
6. `Enter` দিন।
7. এখন build করুন:

```bash
bash build-windows.sh
```

8. `Build successful` দেখালে চালান:

```bash
./build/MonsoonFloodRescue.exe
```

## Game কীভাবে খেলবেন

- `Enter` অথবা `S` → শুরু
- `Left/Right Arrow` → নৌকা চালানো
- মানুষের কাছে গিয়ে `E` → নৌকায় তোলা
- ডান পাশের Flood Shelter-এর কাছে গিয়ে `E` → নামানো
- নৌকায় একসঙ্গে সর্বোচ্চ ২ জন উঠবে
- `P` → Pause
- `R` → Rain on/off
- `N` → Day/Night
- `H` → Help
- `+/-` → পানি বাড়ার গতি পরিবর্তন
- `Esc` → Menu/Exit

## GitHub-এ upload করার সহজ উপায়

1. <https://github.com/>-এ account login করুন।
2. উপরের ডান পাশে `+` → `New repository` চাপুন।
3. Repository name দিন: `Monsoon-Flood-Rescue-GLUT`
4. `Public` select করুন।
5. `Add a README` টিক দেবেন না—এই folder-এ README আগে থেকেই আছে।
6. `Create repository` চাপুন।
7. নতুন page-এ `uploading an existing file` link চাপুন।
8. Project folder-এর ভিতরের সব file ও folder drag করে upload করুন। মূল folder-টিকে একা drag না করে, তার **ভিতরের জিনিসগুলো** upload করবেন।
9. নিচে `Commit changes` চাপুন।
10. Repository page-এর link assignment-এ দিন।

## Upload-এর আগে অবশ্যই

- Group-এর সকল member-এর নাম ও ID README-তে বসাবেন।
- নিজের computer-এ project অন্তত একবার run করবেন।
- Run হওয়া window-এর screenshot নিয়ে `docs/preview.png` replace করলে সবচেয়ে ভালো হবে।
- `build` folder এবং `.exe` upload করার দরকার নেই; `.gitignore` এগুলো বাদ রাখবে।

## ভুল হলে কী করবেন

Error message copy করে ChatGPT-এ পাঠাবেন অথবা পরিষ্কার screenshot দেবেন। কোন step-এ error হয়েছে সেটিও বলবেন। তখন line ধরে ঠিক করা যাবে।
