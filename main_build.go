package main

import (
	"fmt"
	"os"
	"os/exec"
	"runtime"
)

func main() {
	fmt.Println("\033[36m[VRY GO BUILDER] Starting Unified Cross-Platform Compilation Pipeline...\033[0m")

	// 1. تحديد نظام التشغيل الحالي تلقائياً
	currentOS := runtime.GOOS
	fmt.Printf("[VRY GO BUILDER] Host Platform Detected: %s (%s)\n", currentOS, runtime.GOARCH)

	// 2. إنشاء مجلد البناء إذا لم يكن موجوداً
	if _, err := os.Stat("../build"); os.IsNotExist(err) {
		os.Mkdir("../build", 0755)
	}

	// 3. تنفيذ أوامر الـ CMake برمجياً وبسرعة فائقة
	fmt.Println("[VRY GO BUILDER] Executing CMake Meta-Build generation...")
	cmakeCmd := exec.Command("cmake", "..")
	cmakeCmd.Dir = "../build"
	cmakeCmd.Stdout = os.Stdout
	cmakeCmd.Stderr = os.Stderr
	if err := cmakeCmd.Run(); err != nil {
		fmt.Printf("\033[31m[ERROR] CMake configuration failed: %v\033[0m\n", err)
		os.Exit(1)
	}

	// 4. عمل compile نهائي للمحرك بالكامل
	fmt.Println("[VRY GO BUILDER] Compiling VRYENGINE Native Source Binaries...")
	makeCmd := exec.Command("make")
	makeCmd.Dir = "../build"
	makeCmd.Stdout = os.Stdout
	makeCmd.Stderr = os.Stderr
	if err := makeCmd.Run(); err != nil {
		fmt.Printf("\033[31m[ERROR] Compilation failed: %v\033[0m\n", err)
		os.Exit(1)
	}

	fmt.Println("\033[32m[SUCCESS] VRYENGINE Compiled beautifully! Execution file is ready inside build/VRY_Mangement/\033[0m")
}
