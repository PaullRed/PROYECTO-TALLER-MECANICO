$ErrorActionPreference = "Stop"

$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$project = "TallerMecanico_v3"
Set-Location $projectRoot

function Build-And-Run {
    param(
        [Parameter(Mandatory = $true)][string]$Name,
        [Parameter(Mandatory = $true)][string[]]$Sources
    )

    $exe = Join-Path (Join-Path $projectRoot $project) "pruebas/$Name.exe"
    $arguments = @("-std=c++17", "-Wall", "-Wextra", "-pedantic", "-I$project/pruebas/proyecto2", "-I.") + $Sources + @("-o", $exe)

    Write-Host "`n========== Compilando $Name ==========" -ForegroundColor Cyan
    & g++ @arguments
    if ($LASTEXITCODE -ne 0) {
        throw "Falló la compilación de $Name (código $LASTEXITCODE)."
    }

    Write-Host "========== Ejecutando $Name ==========" -ForegroundColor Cyan
    & $exe
    if ($LASTEXITCODE -ne 0) {
        throw "Falló la prueba $Name (código $LASTEXITCODE)."
    }
}

Build-And-Run "prueba_vehiculo" @(
    "$project/vehiculos/Vehiculo.cpp",
    "$project/pruebas/prueba_vehiculo.cpp"
)

Build-And-Run "prueba_gestor_archivos" @(
    "$project/vehiculos/Vehiculo.cpp",
    "$project/pruebas/prueba_gestor_archivos.cpp"
)

Build-And-Run "prueba_operaciones_vehiculo" @(
    "$project/utilidades/Validaciones.cpp",
    "$project/utilidades/Formatos.cpp",
    "$project/vehiculos/Vehiculo.cpp",
    "$project/vehiculos/OperacionesVehiculo.cpp",
    "$project/ordenes/DetalleOrden.cpp",
    "$project/ordenes/OrdenServicio.cpp",
    "$project/pruebas/prueba_operaciones_vehiculo.cpp"
)

Build-And-Run "prueba_operaciones_mecanico" @(
    "$project/utilidades/Validaciones.cpp",
    "$project/utilidades/Formatos.cpp",
    "$project/mecanicos/Mecanico.cpp",
    "$project/ordenes/DetalleOrden.cpp",
    "$project/ordenes/OrdenServicio.cpp",
    "$project/mecanicos/OperacionesMecanico.cpp",
    "$project/pruebas/prueba_operaciones_mecanico.cpp"
)

Build-And-Run "prueba_operaciones_repuesto" @(
    "$project/utilidades/Validaciones.cpp",
    "$project/utilidades/Formatos.cpp",
    "$project/repuestos/Repuesto.cpp",
    "$project/ordenes/DetalleOrden.cpp",
    "$project/ordenes/OrdenServicio.cpp",
    "$project/repuestos/OperacionesRepuesto.cpp",
    "$project/pruebas/prueba_operaciones_repuesto.cpp"
)

Build-And-Run "prueba_operaciones_orden" @(
    "$project/utilidades/Validaciones.cpp",
    "$project/utilidades/Formatos.cpp",
    "$project/vehiculos/Vehiculo.cpp",
    "$project/vehiculos/OperacionesVehiculo.cpp",
    "$project/mecanicos/Mecanico.cpp",
    "$project/mecanicos/OperacionesMecanico.cpp",
    "$project/repuestos/Repuesto.cpp",
    "$project/repuestos/OperacionesRepuesto.cpp",
    "$project/ordenes/DetalleOrden.cpp",
    "$project/ordenes/OrdenServicio.cpp",
    "$project/ordenes/OperacionesOrden.cpp",
    "$project/pruebas/prueba_operaciones_orden.cpp"
)

Build-And-Run "prueba_operaciones_taller" @(
    "$project/taller/Taller.cpp",
    "$project/taller/OperacionesTaller.cpp",
    "$project/pruebas/prueba_operaciones_taller.cpp"
)

Build-And-Run "prueba_mantenimiento_reportes" @(
    "$project/utilidades/Validaciones.cpp",
    "$project/utilidades/Formatos.cpp",
    "$project/taller/Taller.cpp",
    "$project/taller/OperacionesTaller.cpp",
    "$project/vehiculos/Vehiculo.cpp",
    "$project/vehiculos/OperacionesVehiculo.cpp",
    "$project/mecanicos/Mecanico.cpp",
    "$project/mecanicos/OperacionesMecanico.cpp",
    "$project/repuestos/Repuesto.cpp",
    "$project/repuestos/OperacionesRepuesto.cpp",
    "$project/ordenes/DetalleOrden.cpp",
    "$project/ordenes/OrdenServicio.cpp",
    "$project/ordenes/OperacionesOrden.cpp",
    "$project/mantenimiento/Mantenimiento.cpp",
    "$project/reportes/Reportes.cpp",
    "$project/pruebas/prueba_mantenimiento_reportes.cpp"
)

Build-And-Run "prueba_utilidades" @(
    "$project/utilidades/Validaciones.cpp",
    "$project/utilidades/Formatos.cpp",
    "$project/pruebas/prueba_utilidades.cpp"
)

Write-Host "`nTodas las pruebas automatizadas terminaron correctamente." -ForegroundColor Green
