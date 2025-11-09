#!/bin/bash

# Simple build test script
echo "🔨 Testing Guessing Game Build..."
echo "================================"

cd /home/martins/Programming/GuessingGame

echo "📁 Cleaning previous build..."
if [ -d "builddir" ]; then
    rm -rf builddir
fi

echo "🔧 Setting up build directory..."
if ! meson setup builddir; then
    echo "❌ Meson setup failed"
    exit 1
fi

echo "🏗️  Compiling project..."
if ! ninja -C builddir; then
    echo "❌ Build failed"
    exit 1
fi

echo "✅ Build successful!"
echo ""
echo "🎮 To run the game:"
echo "   ./builddir/guessinggame"
echo ""
echo "🎯 Game features:"
echo "   • 10 predefined words (fruits)"
echo "   • Real-time input display"
echo "   • Modern GNOME/libadwaita UI"
echo "   • Professional C architecture"
echo "   • SOLID principles implementation"
echo ""
echo "🏗️  Architecture highlights:"
echo "   • Repository Pattern for word management"
echo "   • MVC separation of concerns"
echo "   • Dependency Injection throughout"
echo "   • Observer Pattern with GObject signals"
echo "   • Strategy Pattern for UI updates"
