#Requires -Version 5.1
<#
.SYNOPSIS
    Rose Shell TUI - Lancement optimisé pour Windows Terminal
    
.DESCRIPTION
    Ce script lance Rose Shell avec le TUI (Terminal User Interface) avancé.
    Il configure automatiquement l'environnement pour un affichage optimal
    dans Windows Terminal et détecte la taille du terminal.

.PARAMETER NoTui
    Désactive le mode TUI et utilise la console classique.

.PARAMETER Programme
    Programme Rose à exécuter avant d'entrer dans le TUI.

.PARAMETER Largeur
    Largeur fixe du TUI (défaut: détection automatique).

.PARAMETER Hauteur
    Hauteur fixe du TUI (défaut: détection automatique).

.EXAMPLE
    .\rose-shell-tui.ps1
    Lance Rose Shell avec le TUI complet.

.EXAMPLE
    .\rose-shell-tui.ps1 -NoTui
    Lance Rose Shell en mode console classique.

.EXAMPLE
    .\rose-shell-tui.ps1 -Programme mon_programme.rose
    Exécute le programme puis entre dans le TUI.

.NOTES
    Auteur: Rose Project
    Version: 0.1.98
    Licence: MIT
#>

param(
    [switch]$NoTui,
    [string]$Programme,
    [int]$Largeur = 0,
    [int]$Hauteur = 0
)

# ═══════════════════════════════════════════════════════════════════════════
# CONFIGURATION DE L'ENVIRONNEMENT
# ═══════════════════════════════════════════════════════════════════════════

# Désactiver/activer le TUI
if ($NoTui) {
    $env:ROSE_NO_TUI = "1"
    $env:ROSE_TUI = "0"
    Write-Host "Mode console classique activé" -ForegroundColor Yellow
} else {
    $env:ROSE_NO_TUI = "0"
    $env:ROSE_TUI = "1"
    Write-Host "Mode TUI avancé activé" -ForegroundColor Green
}

# ═══════════════════════════════════════════════════════════════════════════
# DÉTECTION DE LA TAILLE DU TERMINAL
# ═══════════════════════════════════════════════════════════════════════════

if ($Largeur -eq 0 -or $Hauteur -eq 0) {
    try {
        # Tentative de détection via .NET (Windows PowerShell)
        $rawUI = $Host.UI.RawUI
        $windowSize = $rawUI.WindowSize
        
        if ($Largeur -eq 0) { $Largeur = $windowSize.Width }
        if ($Hauteur -eq 0) { $Hauteur = $windowSize.Height }
    } catch {
        # Repli : valeurs par défaut (Windows Terminal standard)
        Write-Warning "Impossible de détecter la taille du terminal, utilisation des valeurs par défaut"
        if ($Largeur -eq 0) { $Largeur = 120 }
        if ($Hauteur -eq 0) { $Hauteur = 30 }
    }
}

# Ajuster les dimensions si trop petites
if ($Largeur -lt 80) {
    Write-Warning "Largeur du terminal trop petite ($Largeur < 80), ajustement à 80"
    $Largeur = 80
}

if ($Hauteur -lt 24) {
    Write-Warning "Hauteur du terminal trop petite ($Hauteur < 24), ajustement à 24"
    $Hauteur = 24
}

# Exporter les dimensions pour le TUI
$env:ROSE_TUI_LARGEUR = $Largeur
$env:ROSE_TUI_HAUTEUR = $Hauteur

Write-Host "Dimensions du TUI: ${Largeur}x${Hauteur}" -ForegroundColor Cyan

# ═══════════════════════════════════════════════════════════════════════════
# VÉRIFICATION DE L'INSTALLATION
# ═══════════════════════════════════════════════════════════════════════════

# Chercher rose-shell.exe
$roseShellPath = $null
$cheminsPossibles = @(
    "$PSScriptRoot\..\rose\target\release\rose-shell.exe",
    "$PSScriptRoot\..\bin\rose-shell.exe",
    "C:\Program Files\Rose\rose-shell.exe",
    "$env:LOCALAPPDATA\Rose\rose-shell.exe"
)

foreach ($chemin in $cheminsPossibles) {
    if (Test-Path $chemin) {
        $roseShellPath = $chemin
        break
    }
}

# Chercher dans le PATH
if (-not $roseShellPath) {
    $command = Get-Command "rose-shell.exe" -ErrorAction SilentlyContinue
    if ($command) {
        $roseShellPath = $command.Source
    }
}

if (-not $roseShellPath) {
    Write-Error "rose-shell.exe introuvable. Vérifiez que Rose est installé."
    Write-Host "`nChemins recherchés:" -ForegroundColor Yellow
    foreach ($chemin in $cheminsPossibles) {
        Write-Host "  - $chemin"
    }
    Write-Host "  - PATH"
    exit 1
}

Write-Host "rose-shell.exe trouvé: $roseShellPath" -ForegroundColor Green

# ═══════════════════════════════════════════════════════════════════════════
# CONFIGURATION WINDOWS TERMINAL (optionnelle)
# ═══════════════════════════════════════════════════════════════════════════

# Vérifier si on est dans Windows Terminal
$estWindowsTerminal = $false
if ($env:WT_SESSION) {
    $estWindowsTerminal = $true
    Write-Host "Windows Terminal détecté" -ForegroundColor Magenta
} else {
    Write-Host "Terminal classique détecté (conhost, PowerShell, etc.)" -ForegroundColor Yellow
}

# ═══════════════════════════════════════════════════════════════════════════
# LANCEMENT DE ROSE SHELL
# ═══════════════════════════════════════════════════════════════════════════

Write-Host "`n╔════════════════════════════════════════════════════════════════╗" -ForegroundColor Green
Write-Host "║                    ROSE SHELL - DÉMARRAGE                       ║" -ForegroundColor Green
Write-Host "╚════════════════════════════════════════════════════════════════╝`n" -ForegroundColor Green

try {
    if ($Programme) {
        Write-Host "Exécution du programme: $Programme" -ForegroundColor Cyan
        
        # Vérifier que le programme existe
        if (-not (Test-Path $Programme)) {
            Write-Error "Programme introuvable: $Programme"
            exit 1
        }
        
        # Exécuter le programme
        & $roseShellPath $Programme
        
        if ($LASTEXITCODE -ne 0) {
            Write-Warning "Le programme s'est terminé avec le code: $LASTEXITCODE"
        }
        
        Write-Host "`nPassage au TUI..." -ForegroundColor Cyan
    }
    
    # Lancer Rose Shell (TUI ou console selon la configuration)
    & $roseShellPath
    
    $codeRetour = $LASTEXITCODE
    
    if ($codeRetour -ne 0) {
        Write-Host "`n╔════════════════════════════════════════════════════════════════╗" -ForegroundColor Red
        Write-Host "║                    ERREUR LORS DU LANCEMENT                     ║" -ForegroundColor Red
        Write-Host "╚════════════════════════════════════════════════════════════════╝" -ForegroundColor Red
        Write-Host "Code de sortie: $codeRetour" -ForegroundColor Red
    } else {
        Write-Host "`n╔════════════════════════════════════════════════════════════════╗" -ForegroundColor Green
        Write-Host "║                    ROSE SHELL - ARRÊT PROPRE                    ║" -ForegroundColor Green
        Write-Host "╚════════════════════════════════════════════════════════════════╝" -ForegroundColor Green
    }
    
    exit $codeRetour
    
} catch {
    Write-Error "Erreur lors du lancement de Rose Shell: $_"
    exit 1
}
finally {
    # Garder la fenêtre ouverte en cas d'erreur
    if ($LASTEXITCODE -ne 0) {
        Write-Host "`nAppuyez sur Entrée pour fermer cette fenêtre..." -ForegroundColor Yellow
        [void][System.Console]::ReadLine()
    }
}

# ═══════════════════════════════════════════════════════════════════════════
# FIN
# ═══════════════════════════════════════════════════════════════════════════
