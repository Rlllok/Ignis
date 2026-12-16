
mkdir -p build
cp -r data/ build/data

if [ ! -f ./code/third_party/wayland/xdg_shell.h ] || [ ! -f ./code/third_party/wayland/xdg_shell.cpp ]; then
    echo "---- Create xdg_shell_protocol files"
    wayland-scanner client-header ./code/third_party/wayland/protocols/xdg-shell.xml ./code/third_party/wayland/xdg_shell.h
    wayland-scanner private-code ./code/third_party/wayland/protocols/xdg-shell.xml ./code/third_party/wayland/xdg_shell.cpp
fi
if [ ! -f ./code/third_party/wayland/relative_pointer_unstable_v1.h ] || [ ! -f ./code/third_party/wayland/relative_pointer_unstable_v1.cpp ]; then
    echo "---- Create relative_pointer_unstable_v1_protocol files"
    wayland-scanner client-header ./code/third_party/wayland/protocols/relative-pointer-unstable-v1.xml ./code/third_party/wayland/relative_pointer_unstable_v1.h
    wayland-scanner private-code ./code/third_party/wayland/protocols/relative-pointer-unstable-v1.xml ./code/third_party/wayland/relative_pointer_unstable_v1.cpp
fi
if [ ! -f ./code/third_party/wayland/pointer_constraints_unstable_v1.h ] || [ ! -f ./code/third_party/wayland/pointer_constraints_unstable_v1.cpp ]; then
    echo "---- Create pointer_constrains_unstable_v1_protocol files"
    wayland-scanner client-header ./code/third_party/wayland/protocols/pointer-constraints-unstable-v1.xml ./code/third_party/wayland/pointer_constraints_unstable_v1.h
 p  wayland-scanner private-code ./code/third_party/wayland/protocols/pointer-constraints-unstable-v1.xml ./code/third_party/wayland/pointer_constraints_unstable_v1.cpp
fi

#warnings="-Wconversion"
include_flags="-Icode/"
default_links="-framework Cocoa -framework Quartz -framework Metal -framework CoreAudio"
defines="-DIGNIS_DEBUG -DIGNIS_PLATFORM_MACOS -DIGNIS_ARCHITECTURE_ARM"

echo "**************************************************"
echo "Compilation started."
echo "**************************************************"

if [ "$1" == "macos"  ]; then
  time (
    clang -x objective-c -fobjc-arc -g ./code/app/macos.c -o build/macos $warnings $defines $default_links $include_flags;
  );
fi

if [ "$1" == "topdown"  ]; then
  time (
    clang -x objective-c -fobjc-arc -g ./code/topdown/topdown.c -o build/topdown $warnings $defines $default_links $include_flags;
  );
fi

if [ "$1" == "mask"  ]; then
  time (
    clang -x objective-c -fobjc-arc -g ./code/app/mask/mask.c -o build/mask $warnings $defines $default_links $include_flags;
  );
fi

if [ "$1" == "asteroids"  ]; then
  time (
    clang -x objective-c -fobjc-arc -g ./code/app/asteroids.c -o build/asteroids $warnings $defines $default_links $include_flags;
  );
fi

if [ "$1" == "gemling"  ]; then
  time (
    clang -x objective-c -fobjc-arc -g ./code/gemling/gemling_main.c -o build/gemling $warnings $defines $default_links $include_flags;
  );
fi

if [ "$1" == "rolling_ball"  ]; then
  time (
    clang -x objective-c -fobjc-arc -g ./code/rolling_ball/main.c -o build/rolling_ball $warnings $defines $default_links $include_flags;
  );
fi

if [ "$1" == "ui_demo"  ]; then
  Echo "Building ui_demo"
  time (
    clang -x objective-c -fobjc-arc -g ./code/app/ui_demo.c -o build/ui_demo $warnings $defines $default_links $include_flags;
  );
fi

echo "**************************************************"
echo "Compilation ended."
echo "**************************************************"
