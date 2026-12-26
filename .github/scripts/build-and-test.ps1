param(
    [Parameter(Mandatory = $true)]
    [ValidateSet("ON", "OFF")]
    [string]$LegacyRenderer,

    [ValidateSet("x64", "Win32")]
    [string]$Platform = "x64"
)

$ErrorActionPreference = "Stop"

$repositoryDir = [System.IO.Path]::GetFullPath((Join-Path $PSScriptRoot "../.."))
$buildDir = if ($env:COIN_CI_BUILD_DIR) {
    $env:COIN_CI_BUILD_DIR
} else {
    Join-Path $repositoryDir "cmake_build_dir"
}
$installDir = if ($env:COIN_CI_INSTALL_DIR) {
    $env:COIN_CI_INSTALL_DIR
} else {
    Join-Path $repositoryDir "cmake_install_dir"
}
$smokeBuildDir = if ($env:COIN_CI_SMOKE_BUILD_DIR) {
    $env:COIN_CI_SMOKE_BUILD_DIR
} else {
    Join-Path $repositoryDir "installed-package-smoke"
}

# Set COIN_CI_TESTS to OFF to only build.
$tests = if ($env:COIN_CI_TESTS) { $env:COIN_CI_TESTS } else { "ON" }

$configureArguments = @(
    "-S", $repositoryDir,
    "-B", $buildDir,
    "-G", "Visual Studio 17 2022",
    "-A", $Platform,
    "-DCMAKE_INSTALL_PREFIX=$installDir",
    "-DCOIN_BUILD_LEGACY_GL_RENDERER=$LegacyRenderer",
    "-DCOIN_BUILD_TESTS=$tests"
)
# COIN_CI_CMAKE_OPTIONS holds extra options, separated by spaces, and
# COIN_CI_DEPS a directory with other libraries.
if ($env:COIN_CI_CMAKE_OPTIONS) {
    $configureArguments += -split $env:COIN_CI_CMAKE_OPTIONS
}
if ($env:COIN_CI_DEPS) {
    $configureArguments += "-DCMAKE_PREFIX_PATH=$env:COIN_CI_DEPS"
}
cmake @configureArguments
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

cmake --build $buildDir --target INSTALL --config Release --parallel 2
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

if ($tests -eq "OFF") {
    Write-Host "The tests are not run."
} else {
    if ($env:COIN_CI_TEST_DLLS) {
        # The X3D tests need the OpenGL of Mesa. SoOffscreenRenderer can not make a
        # context with it, so the other tests use the one of Windows.
        $binDir = Join-Path $buildDir "bin"
        Copy-Item (Join-Path $env:COIN_CI_TEST_DLLS "zlib1.dll") $binDir
        ctest --test-dir $buildDir -C Release --output-on-failure -E "^X3D_"
        $result = $LASTEXITCODE
        Copy-Item (Join-Path $env:COIN_CI_TEST_DLLS "*.dll") $binDir
        ctest --test-dir $buildDir -C Release --output-on-failure -R "^X3D_"
        if ($result -ne 0) { exit $result }
    } else {
        ctest --test-dir $buildDir -C Release --output-on-failure
    }
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

$smokeConfigureArguments = @(
    "-S", (Join-Path $repositoryDir "testsuite/installed-package-smoke"),
    "-B", $smokeBuildDir,
    "-G", "Visual Studio 17 2022",
    "-A", $Platform,
    "-DCMAKE_PREFIX_PATH=$installDir",
    "-DCOIN_EXPECT_LEGACY_GL_RENDERER=$LegacyRenderer"
)
cmake @smokeConfigureArguments
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

cmake --build $smokeBuildDir --config Release --parallel 2
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
