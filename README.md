# PoultryPro

PoultryPro is a Qt Widgets desktop application for entering a poultry-farm production cycle and viewing a basic end-of-cycle financial summary. The C++/Qt source bundle is in `PoultryPro_Source.zip`.

## Features in the included source

- Enter farm rent, operating costs, chick price, and starting flock size.
- Enter starter and grower feed costs.
- Record natural and illness-related mortality and display the current day and remaining birds.
- Add vaccination rows with a day, name, status, and cost.
- Enter final sale weight and market price, then display revenue, costs, vaccination costs, mortality count, and net profit or loss.

## Build and run

Requirements: CMake 3.19 or newer, a C++ compiler, and Qt 6.5 or newer with Core and Widgets.

```bash
unzip PoultryPro_Source.zip
cd PoultryPro
cmake -S . -B build
cmake --build build --config Release
```

Run `./build/oop3` on Linux/macOS or `build\Release\oop3.exe` on Windows, using the output location produced by your generator. Qt must be available to CMake at configure time.

## Current limits

The included C++ source keeps the cycle data in memory only; closing the app does not save it. The cost formula currently adds the starter and grower feed inputs, but the finisher-feed and daily-consumption fields are not used in the final total. The UI contains an edit/remove vaccination control, but the included C++ source has no handler for it. The build was not run here because Qt 6 is not installed. Build-cache files and the prebuilt executable from the archive are not included.

Noureldin's CV identifies him as the team lead for PoultryPro. This README describes only the behavior visible in the source bundle.
