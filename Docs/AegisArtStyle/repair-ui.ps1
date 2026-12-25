# Preview by default. Only -Apply can replace the selected project assets.
[CmdletBinding(SupportsShouldProcess)]
param(
  [ValidateSet('All','Buttons','Frames','HUD','VFX','Tiles','Discs')]
  [string[]]$Group = @('All'),
  [string]$OutputDirectory,
  [switch]$Apply
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$Root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
if (!(Test-Path -LiteralPath (Join-Path $Root 'StoneDefence.uproject'))) { throw 'Missing project' }
$StonePath = Join-Path $Root 'Content\Aegis\Tiles\T_Stone.png'
if ($Apply -and $OutputDirectory) { throw 'Choose -Apply or -OutputDirectory, not both.' }
if (!$OutputDirectory) { $OutputDirectory = Join-Path $Root 'Saved\AegisArtPreview' }
$OutputDirectory = [IO.Path]::GetFullPath($OutputDirectory)
$ContentDir = [IO.Path]::GetFullPath((Join-Path $Root 'Content'))
if (!$Apply -and ($OutputDirectory + '\').StartsWith($ContentDir + '\', [StringComparison]::OrdinalIgnoreCase)) {
  throw 'Preview output must be outside Content.'
}
$BackupDirectory = Join-Path $Root ('Saved\AegisArtBackups\' + (Get-Date -Format 'yyyyMMdd-HHmmss-fff'))
function Test-Group([string]$Name) { ($Group -contains 'All') -or ($Group -contains $Name) }
function C([int]$a, [int]$r, [int]$g, [int]$b) {
  [System.Drawing.Color]::FromArgb($a, $r, $g, $b)
}
$ColInk     = C 255 27 36 34
$ColInkDeep = C 255 18 24 22
$ColMoss    = C 255 61 79 72
$ColGold    = C 255 196 163 90
$ColGoldHi  = C 255 222 196 128
$ColGoldLo  = C 255 138 112 58
$ColJade    = C 255 78 200 182
$ColJadeLo  = C 255 46 120 110
$ColBlood   = C 255 139 46 58
$ColOrange  = C 255 212 120 58
$ColParch   = C 255 232 220 196
$ColClear   = C 0 0 0 0

function New-Bmp([int]$w, [int]$h) {
  $bmp = New-Object System.Drawing.Bitmap $w, $h, ([System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $g.Clear($ColClear)
  $g.Dispose()
  return $bmp
}

function Get-G([System.Drawing.Bitmap]$bmp) {
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
  $g.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
  $g.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
  $g.CompositingQuality = [System.Drawing.Drawing2D.CompositingQuality]::HighQuality
  return $g
}

function Save-Png([System.Drawing.Bitmap]$bmp, [string]$rel) {
  if (!$rel.StartsWith('Content\Aegis\')) { throw "Unexpected asset path $rel" }
  $path = if ($Apply) { Join-Path $Root $rel } else {
    Join-Path $OutputDirectory $rel.Substring('Content\Aegis\'.Length)
  }
  if (!$PSCmdlet.ShouldProcess($path, 'Write PNG')) { return }
  $dir = Split-Path $path -Parent
  [IO.Directory]::CreateDirectory($dir) | Out-Null
  $tmp = Join-Path $dir ([IO.Path]::GetRandomFileName())
  try {
    $bmp.Save($tmp, [System.Drawing.Imaging.ImageFormat]::Png)
    if ([IO.File]::Exists($path)) {
      if ($Apply) {
        $backup = Join-Path $BackupDirectory $rel.Substring('Content\Aegis\'.Length)
        [IO.Directory]::CreateDirectory((Split-Path $backup -Parent)) | Out-Null
        [IO.File]::Replace($tmp, $path, $backup)
      } else {
        [IO.File]::Replace($tmp, $path, [NullString]::Value)
      }
    } else { [IO.File]::Move($tmp, $path) }
  } finally {
    if ([IO.File]::Exists($tmp)) { [IO.File]::Delete($tmp) }
  }
  Write-Host "wrote $path"
}
function Fill-Stone([System.Drawing.Graphics]$g, [System.Drawing.Rectangle]$rect, [System.Drawing.Bitmap]$stone, [int]$darken) {
  $brush = New-Object System.Drawing.TextureBrush $stone, ([System.Drawing.Drawing2D.WrapMode]::Tile)
  $g.FillRectangle($brush, $rect)
  $brush.Dispose()
  if ($darken -gt 0) {
    $overlay = New-Object System.Drawing.SolidBrush (C $darken 12 16 15)
    $g.FillRectangle($overlay, $rect)
    $overlay.Dispose()
  }
}

function Draw-CornerTicks([System.Drawing.Graphics]$g, [int]$x, [int]$y, [int]$w, [int]$h, [System.Drawing.Color]$col, [int]$len) {
  $pen = New-Object System.Drawing.Pen $col, 2
  $x2 = $x + $w
  $y2 = $y + $h
  $g.DrawLine($pen, $x, $y, ($x + $len), $y)
  $g.DrawLine($pen, $x, $y, $x, ($y + $len))
  $g.DrawLine($pen, $x2, $y, ($x2 - $len), $y)
  $g.DrawLine($pen, $x2, $y, $x2, ($y + $len))
  $g.DrawLine($pen, $x, $y2, ($x + $len), $y2)
  $g.DrawLine($pen, $x, $y2, $x, ($y2 - $len))
  $g.DrawLine($pen, $x2, $y2, ($x2 - $len), $y2)
  $g.DrawLine($pen, $x2, $y2, $x2, ($y2 - $len))
  $pen.Dispose()
}

function Draw-Button([int]$w, [int]$h, [string]$state, [System.Drawing.Bitmap]$stone) {
  $bmp = New-Bmp $w $h
  $g = Get-G $bmp
  $darken = 90
  $gold = $ColGold
  $inner = $ColGoldLo
  if ($state -eq 'Hor') { $darken = 55; $gold = $ColGoldHi; $inner = $ColGold }
  if ($state -eq 'Press') { $darken = 130; $gold = $ColGoldLo; $inner = C 255 90 74 40 }
  Fill-Stone $g (New-Object System.Drawing.Rectangle 0, 0, $w, $h) $stone $darken
  $edge = New-Object System.Drawing.Pen $gold, 3
  $g.DrawRectangle($edge, 2, 2, $w - 5, $h - 5)
  $edge.Dispose()
  $inPen = New-Object System.Drawing.Pen $inner, 1
  $g.DrawRectangle($inPen, 8, 8, $w - 17, $h - 17)
  $inPen.Dispose()
  Draw-CornerTicks $g 10 10 ($w - 20) ($h - 20) $gold 12
  if ($state -eq 'Press') {
    $shade = New-Object System.Drawing.SolidBrush (C 70 0 0 0)
    $g.FillRectangle($shade, 10, 10, $w - 20, $h - 20)
    $shade.Dispose()
  }
  $g.Dispose()
  return $bmp
}

function Draw-Tab([int]$w, [int]$h, [bool]$on, [System.Drawing.Bitmap]$stone) {
  $bmp = New-Bmp $w $h
  $g = Get-G $bmp
  $darken = if ($on) { 50 } else { 110 }
  Fill-Stone $g (New-Object System.Drawing.Rectangle 0, 0, $w, $h) $stone $darken
  $gold = if ($on) { $ColGoldHi } else { $ColGoldLo }
  $pen = New-Object System.Drawing.Pen $gold, 2
  $g.DrawRectangle($pen, 1, 1, $w - 3, $h - 3)
  $pen.Dispose()
  if ($on) {
    $bar = New-Object System.Drawing.SolidBrush $ColGoldHi
    $g.FillRectangle($bar, 8, $h - 8, $w - 16, 4)
    $bar.Dispose()
  }
  $g.Dispose()
  return $bmp
}

function Draw-Frame([int]$w, [int]$h, [int]$border, [bool]$hollowCenter, [System.Drawing.Bitmap]$stone) {
  $bmp = New-Bmp $w $h
  $g = Get-G $bmp
  Fill-Stone $g (New-Object System.Drawing.Rectangle 0, 0, $w, $h) $stone 70
  $pen = New-Object System.Drawing.Pen $ColGold, 2
  $g.DrawRectangle($pen, 3, 3, $w - 7, $h - 7)
  $pen.Dispose()
  $inPen = New-Object System.Drawing.Pen $ColGoldLo, 1
  $g.DrawRectangle($inPen, $border - 4, $border - 4, $w - 2 * ($border - 4) - 1, $h - 2 * ($border - 4) - 1)
  $inPen.Dispose()
  Draw-CornerTicks $g 8 8 ($w - 16) ($h - 16) $ColGold 14
  $g.Dispose()
  if ($hollowCenter) {
    for ($y = $border; $y -lt ($h - $border); $y++) {
      for ($x = $border; $x -lt ($w - $border); $x++) {
        $bmp.SetPixel($x, $y, $ColClear)
      }
    }
  }
  return $bmp
}

function Draw-CircleMask([int]$size, [int]$outerR, [int]$innerR, [System.Drawing.Color]$ring, [int]$ringW, [bool]$fillInner, [System.Drawing.Color]$innerCol) {
  $bmp = New-Bmp $size $size
  $cx = $size / 2.0
  $cy = $size / 2.0
  for ($y = 0; $y -lt $size; $y++) {
    for ($x = 0; $x -lt $size; $x++) {
      $dx = $x + 0.5 - $cx
      $dy = $y + 0.5 - $cy
      $d = [Math]::Sqrt($dx * $dx + $dy * $dy)
      if ($d -le $outerR -and $d -ge ($outerR - $ringW)) {
        $t = 1.0 - [Math]::Abs($d - ($outerR - $ringW / 2.0)) / ($ringW / 2.0 + 0.01)
        $a = [Math]::Max(0, [Math]::Min(255, [int](255 * $t)))
        $bmp.SetPixel($x, $y, (C $a $ring.R $ring.G $ring.B))
      } elseif ($fillInner -and $d -lt ($outerR - $ringW) -and $d -ge $innerR) {
        $bmp.SetPixel($x, $y, $innerCol)
      } elseif ($fillInner -and $d -lt $innerR) {
        $bmp.SetPixel($x, $y, $innerCol)
      }
    }
  }
  return $bmp
}

function Draw-BuildRange {
  $size = 512
  $bmp = New-Bmp $size $size
  $cx = 256.0; $cy = 256.0
  $outer = 236.0; $inner = 214.0
  for ($y = 0; $y -lt $size; $y++) {
    for ($x = 0; $x -lt $size; $x++) {
      $dx = $x + 0.5 - $cx; $dy = $y + 0.5 - $cy
      $d = [Math]::Sqrt($dx * $dx + $dy * $dy)
      if ($d -le $outer -and $d -ge $inner) {
        $mid = ($outer + $inner) / 2.0
        $t = 1.0 - [Math]::Abs($d - $mid) / (($outer - $inner) / 2.0)
        $a = [int](40 + 180 * [Math]::Max(0, $t))
        $bmp.SetPixel($x, $y, (C $a 78 200 182))
      }
    }
  }
  return $bmp
}

function Draw-CDOverlay {
  $size = 256
  $bmp = New-Bmp $size $size
  $cx = 128.0; $cy = 128.0
  for ($y = 0; $y -lt $size; $y++) {
    for ($x = 0; $x -lt $size; $x++) {
      $dx = $x + 0.5 - $cx; $dy = $y + 0.5 - $cy
      $d = [Math]::Sqrt($dx * $dx + $dy * $dy)
      if ($d -le 118 -and $d -ge 108) {
        $bmp.SetPixel($x, $y, $ColGold)
      } elseif ($d -lt 108) {
        $bmp.SetPixel($x, $y, (C 170 18 24 22))
      }
    }
  }
  return $bmp
}

function Draw-DiscIcon([int]$size, [scriptblock]$paint, [System.Drawing.Bitmap]$stone) {
  $bmp = New-Bmp $size $size
  $g = Get-G $bmp
  $cx = $size / 2.0; $cy = $size / 2.0; $r = $size * 0.46
  $path = New-Object System.Drawing.Drawing2D.GraphicsPath
  $path.AddEllipse([float]($cx - $r), [float]($cy - $r), [float](2 * $r), [float](2 * $r))
  $g.SetClip($path)
  Fill-Stone $g (New-Object System.Drawing.Rectangle 0, 0, $size, $size) $stone 80
  $g.ResetClip()
  $pen = New-Object System.Drawing.Pen $ColGold, ([Math]::Max(2, [int]($size / 64)))
  $g.DrawEllipse($pen, [float]($cx - $r), [float]($cy - $r), [float](2 * $r), [float](2 * $r))
  $pen.Dispose()
  & $paint $g $size
  $g.Dispose()
  $path.Dispose()
  # hard clip outside disc
  for ($y = 0; $y -lt $size; $y++) {
    for ($x = 0; $x -lt $size; $x++) {
      $dx = $x + 0.5 - $cx; $dy = $y + 0.5 - $cy
      if (($dx * $dx + $dy * $dy) -gt ($r + 1) * ($r + 1)) {
        $bmp.SetPixel($x, $y, $ColClear)
      }
    }
  }
  return $bmp
}

function Draw-GoldCoin([System.Drawing.Bitmap]$stone) {
  Draw-DiscIcon 256 {
    param($g, $size)
    $coin = New-Object System.Drawing.SolidBrush $ColGoldLo
    $g.FillEllipse($coin, 62, 62, 132, 132)
    $coin.Dispose()
    $rim = New-Object System.Drawing.Pen $ColGoldHi, 6
    $g.DrawEllipse($rim, 62, 62, 132, 132)
    $rim.Dispose()
    $inner = New-Object System.Drawing.Pen $ColGold, 2
    $g.DrawEllipse($inner, 78, 78, 100, 100)
    $inner.Dispose()
    $gem = New-Object System.Drawing.Drawing2D.GraphicsPath
    $gem.AddPolygon([System.Drawing.Point[]]@(
      (New-Object System.Drawing.Point 128, 92),
      (New-Object System.Drawing.Point 156, 128),
      (New-Object System.Drawing.Point 128, 164),
      (New-Object System.Drawing.Point 100, 128)
    ))
    $jb = New-Object System.Drawing.SolidBrush $ColJade
    $g.FillPath($jb, $gem)
    $jb.Dispose()
    $jp = New-Object System.Drawing.Pen $ColGoldHi, 2
    $g.DrawPath($jp, $gem)
    $jp.Dispose()
    $gem.Dispose()
  } $stone
}

function Draw-Mark {
  $size = 256
  $bmp = New-Bmp $size $size
  $g = Get-G $bmp
  $outer = New-Object System.Drawing.Drawing2D.GraphicsPath
  $outer.AddPolygon([System.Drawing.Point[]]@(
    (New-Object System.Drawing.Point 128, 28),
    (New-Object System.Drawing.Point 214, 62),
    (New-Object System.Drawing.Point 204, 150),
    (New-Object System.Drawing.Point 128, 228),
    (New-Object System.Drawing.Point 52, 150),
    (New-Object System.Drawing.Point 42, 62)
  ))
  $br = New-Object System.Drawing.SolidBrush $ColGold
  $g.FillPath($br, $outer)
  $br.Dispose()
  $inner = New-Object System.Drawing.Drawing2D.GraphicsPath
  $inner.AddPolygon([System.Drawing.Point[]]@(
    (New-Object System.Drawing.Point 128, 48),
    (New-Object System.Drawing.Point 194, 74),
    (New-Object System.Drawing.Point 186, 146),
    (New-Object System.Drawing.Point 128, 206),
    (New-Object System.Drawing.Point 70, 146),
    (New-Object System.Drawing.Point 62, 74)
  ))
  $ink = New-Object System.Drawing.SolidBrush $ColInk
  $g.FillPath($ink, $inner)
  $ink.Dispose()
  $gem = New-Object System.Drawing.Drawing2D.GraphicsPath
  $gem.AddPolygon([System.Drawing.Point[]]@(
    (New-Object System.Drawing.Point 128, 78),
    (New-Object System.Drawing.Point 156, 128),
    (New-Object System.Drawing.Point 128, 178),
    (New-Object System.Drawing.Point 100, 128)
  ))
  $jb = New-Object System.Drawing.SolidBrush $ColJade
  $g.FillPath($jb, $gem)
  $jb.Dispose()
  $jp = New-Object System.Drawing.Pen $ColParch, 2
  $g.DrawPath($jp, $gem)
  $jp.Dispose()
  $g.Dispose()
  $outer.Dispose(); $inner.Dispose(); $gem.Dispose()
  return $bmp
}

function Draw-Pip([string]$kind) {
  $size = 64
  $bmp = New-Bmp $size $size
  $g = Get-G $bmp
  if ($kind -eq 'Keep') {
    $path = New-Object System.Drawing.Drawing2D.GraphicsPath
    $path.AddPolygon([System.Drawing.Point[]]@(
      (New-Object System.Drawing.Point 32, 6),
      (New-Object System.Drawing.Point 54, 16),
      (New-Object System.Drawing.Point 50, 40),
      (New-Object System.Drawing.Point 32, 58),
      (New-Object System.Drawing.Point 14, 40),
      (New-Object System.Drawing.Point 10, 16)
    ))
    $br = New-Object System.Drawing.SolidBrush $ColGold
    $g.FillPath($br, $path)
    $br.Dispose()
    $gem = New-Object System.Drawing.SolidBrush $ColJade
    $g.FillPolygon($gem, [System.Drawing.Point[]]@(
      (New-Object System.Drawing.Point 32, 20),
      (New-Object System.Drawing.Point 40, 32),
      (New-Object System.Drawing.Point 32, 44),
      (New-Object System.Drawing.Point 24, 32)
    ))
    $gem.Dispose()
    $path.Dispose()
  } elseif ($kind -eq 'Tower') {
    $br = New-Object System.Drawing.SolidBrush $ColJade
    $g.FillPolygon($br, [System.Drawing.Point[]]@(
      (New-Object System.Drawing.Point 32, 8),
      (New-Object System.Drawing.Point 56, 32),
      (New-Object System.Drawing.Point 32, 56),
      (New-Object System.Drawing.Point 8, 32)
    ))
    $br.Dispose()
    $pen = New-Object System.Drawing.Pen $ColGold, 2
    $g.DrawPolygon($pen, [System.Drawing.Point[]]@(
      (New-Object System.Drawing.Point 32, 8),
      (New-Object System.Drawing.Point 56, 32),
      (New-Object System.Drawing.Point 32, 56),
      (New-Object System.Drawing.Point 8, 32)
    ))
    $pen.Dispose()
  } else {
    $br = New-Object System.Drawing.SolidBrush $ColBlood
    $g.FillPolygon($br, [System.Drawing.Point[]]@(
      (New-Object System.Drawing.Point 10, 12),
      (New-Object System.Drawing.Point 54, 12),
      (New-Object System.Drawing.Point 32, 56)
    ))
    $br.Dispose()
    $dot = New-Object System.Drawing.SolidBrush $ColOrange
    $g.FillEllipse($dot, 28, 20, 8, 8)
    $dot.Dispose()
  }
  $g.Dispose()
  return $bmp
}

function Draw-HudIcon([string]$kind) {
  $size = 128
  $bmp = New-Bmp $size $size
  $g = Get-G $bmp
  $goldPen = New-Object System.Drawing.Pen $ColGold, 6
  $goldPen.StartCap = [System.Drawing.Drawing2D.LineCap]::Round
  $goldPen.EndCap = [System.Drawing.Drawing2D.LineCap]::Round
  $br = New-Object System.Drawing.SolidBrush $ColGold
  switch ($kind) {
    'Death' {
      $g.DrawEllipse($goldPen, 34, 22, 60, 70)
      $g.FillEllipse($br, 48, 44, 12, 14)
      $g.FillEllipse($br, 68, 44, 12, 14)
      $g.DrawLine($goldPen, 52, 78, 76, 78)
    }
    'Kill' {
      $bloodPen = New-Object System.Drawing.Pen $ColBlood, 7
      $bloodPen.StartCap = [System.Drawing.Drawing2D.LineCap]::Round
      $bloodPen.EndCap = [System.Drawing.Drawing2D.LineCap]::Round
      $g.DrawLine($bloodPen, 38, 30, 58, 98)
      $g.DrawLine($bloodPen, 58, 26, 74, 100)
      $g.DrawLine($bloodPen, 78, 32, 90, 96)
      $bloodPen.Dispose()
    }
    'Time' {
      $g.DrawEllipse($goldPen, 24, 24, 80, 80)
      $g.DrawLine($goldPen, 64, 64, 64, 40)
      $g.DrawLine($goldPen, 64, 64, 86, 74)
    }
    'Lock' {
      $g.DrawArc($goldPen, 42, 22, 44, 44, 200, 140)
      $g.FillRectangle($br, 36, 58, 56, 46)
      $hole = New-Object System.Drawing.SolidBrush $ColInkDeep
      $g.FillEllipse($hole, 58, 72, 12, 12)
      $hole.Dispose()
    }
    'Close' {
      $g.DrawLine($goldPen, 36, 36, 92, 92)
      $g.DrawLine($goldPen, 92, 36, 36, 92)
    }
    'Play' {
      $g.FillPolygon($br, [System.Drawing.Point[]]@(
        (New-Object System.Drawing.Point 44, 30),
        (New-Object System.Drawing.Point 98, 64),
        (New-Object System.Drawing.Point 44, 98)
      ))
    }
    'Pause' {
      $g.FillRectangle($br, 40, 30, 16, 68)
      $g.FillRectangle($br, 72, 30, 16, 68)
    }
    'Prev' {
      $g.FillPolygon($br, [System.Drawing.Point[]]@(
        (New-Object System.Drawing.Point 84, 30),
        (New-Object System.Drawing.Point 40, 64),
        (New-Object System.Drawing.Point 84, 98)
      ))
    }
    'Next' {
      $g.FillPolygon($br, [System.Drawing.Point[]]@(
        (New-Object System.Drawing.Point 44, 30),
        (New-Object System.Drawing.Point 88, 64),
        (New-Object System.Drawing.Point 44, 98)
      ))
    }
    'CheckOff' {
      $g.DrawRectangle($goldPen, 28, 28, 72, 72)
    }
    'CheckOn' {
      $g.DrawRectangle($goldPen, 28, 28, 72, 72)
      $g.DrawLine($goldPen, 42, 66, 58, 84)
      $g.DrawLine($goldPen, 58, 84, 90, 44)
    }
    'Settings' {
      $g.DrawEllipse($goldPen, 28, 28, 72, 72)
      $g.FillEllipse($br, 52, 52, 24, 24)
      for ($i = 0; $i -lt 8; $i++) {
        $ang = $i * [Math]::PI / 4
        $x1 = 64 + [Math]::Cos($ang) * 28
        $y1 = 64 + [Math]::Sin($ang) * 28
        $x2 = 64 + [Math]::Cos($ang) * 46
        $y2 = 64 + [Math]::Sin($ang) * 46
        $g.DrawLine($goldPen, [int]$x1, [int]$y1, [int]$x2, [int]$y2)
      }
    }
  }
  $br.Dispose(); $goldPen.Dispose(); $g.Dispose()
  return $bmp
}

function Draw-Vfx([string]$kind) {
  $size = 256
  $bmp = New-Bmp $size $size
  $cx = 128.0; $cy = 128.0
  for ($y = 0; $y -lt $size; $y++) {
    for ($x = 0; $x -lt $size; $x++) {
      $dx = $x + 0.5 - $cx; $dy = $y + 0.5 - $cy
      $d = [Math]::Sqrt($dx * $dx + $dy * $dy)
      switch ($kind) {
        'SparkJade' {
          $ax = [Math]::Abs($dx) / 18.0 + [Math]::Abs($dy) / 70.0
          if ($ax -lt 1) {
            $a = [int](255 * (1 - $ax))
            $bmp.SetPixel($x, $y, (C $a 78 200 182))
          }
        }
        'SparkGold' {
          $ax = [Math]::Abs($dx) / 14.0 + [Math]::Abs($dy) / 48.0
          if ($ax -lt 1) {
            $a = [int](255 * (1 - $ax))
            $bmp.SetPixel($x, $y, (C $a 196 163 90))
          }
        }
        'ChipStone' {
          $inside = ($dx -gt -28 -and $dx -lt 34 -and $dy -gt -22 -and $dy -lt 30 -and ($dx + $dy) -lt 40 -and ($dx - $dy) -gt -36)
          if ($inside) {
            $n = (($x * 13 + $y * 7) % 17)
            $bmp.SetPixel($x, $y, (C 255 (90 + $n) (92 + $n) (86 + $n)))
          }
        }
        'PuffBlood' {
          if ($d -lt 70) {
            $t = 1 - ($d / 70.0)
            $a = [int](200 * $t * $t)
            $bmp.SetPixel($x, $y, (C $a 139 46 58))
          }
        }
      }
    }
  }
  return $bmp
}

function Force-Opaque([string]$rel) {
  $path = Join-Path $Root $rel
  $src = [System.Drawing.Bitmap]::FromFile($path)
  $bmp = New-Object System.Drawing.Bitmap $src.Width, $src.Height, ([System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
  for ($y = 0; $y -lt $src.Height; $y++) {
    for ($x = 0; $x -lt $src.Width; $x++) {
      $c = $src.GetPixel($x, $y)
      $bmp.SetPixel($x, $y, (C 255 $c.R $c.G $c.B))
    }
  }
  $src.Dispose()
  Save-Png $bmp $rel
  $bmp.Dispose()
}

function Punch-Circle([string]$rel) {
  $path = Join-Path $Root $rel
  $src = [System.Drawing.Bitmap]::FromFile($path)
  $bmp = New-Object System.Drawing.Bitmap $src.Width, $src.Height, ([System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
  $cx = $src.Width / 2.0; $cy = $src.Height / 2.0
  $r = [Math]::Min($src.Width, $src.Height) * 0.49
  for ($y = 0; $y -lt $src.Height; $y++) {
    for ($x = 0; $x -lt $src.Width; $x++) {
      $c = $src.GetPixel($x, $y)
      $dx = $x + 0.5 - $cx; $dy = $y + 0.5 - $cy
      if (($dx * $dx + $dy * $dy) -gt $r * $r) {
        $bmp.SetPixel($x, $y, $ColClear)
      } else {
        $bmp.SetPixel($x, $y, $c)
      }
    }
  }
  $src.Dispose()
  Save-Png $bmp $rel
  $bmp.Dispose()
}

if (Test-Group 'Tiles') {
Force-Opaque 'Content\Aegis\Tiles\T_Stone.png'
Force-Opaque 'Content\Aegis\Tiles\T_Corruption.png'

}
# Load stone as 32bpp
$stoneSrc = [System.Drawing.Bitmap]::FromFile($StonePath)
$stone = New-Object System.Drawing.Bitmap $stoneSrc.Width, $stoneSrc.Height, ([System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
$gs = [System.Drawing.Graphics]::FromImage($stone)
$gs.DrawImage($stoneSrc, 0, 0, $stoneSrc.Width, $stoneSrc.Height)
$gs.Dispose(); $stoneSrc.Dispose()

if (Test-Group 'Buttons') {
foreach ($state in @('Nor', 'Hor', 'Press')) {
  $btn = Draw-Button 512 128 $state $stone
  Save-Png $btn "Content\Aegis\UI\Hall\T_Btn_$state.png"
  Save-Png $btn "Content\Aegis\UI\Common\T_PopupBtn_$state.png"
  $retName = if ($state -eq 'Nor') { 'T_Return.png' } else { "T_Return_$state.png" }
  Save-Png $btn "Content\Aegis\UI\Select\$retName"
  $btn.Dispose()
}

$tabOff = Draw-Tab 256 64 $false $stone
$tabOn = Draw-Tab 256 64 $true $stone
Save-Png $tabOff 'Content\Aegis\UI\Hall\T_SettingsTab_Off.png'
Save-Png $tabOn 'Content\Aegis\UI\Hall\T_SettingsTab_On.png'
$tabOff.Dispose(); $tabOn.Dispose()

}
if (Test-Group 'Frames') {
$mini = Draw-Frame 512 512 48 $true $stone
Save-Png $mini 'Content\Aegis\UI\Game\T_MiniMapFrame.png'
$mini.Dispose()

$lvl = Draw-Frame 256 256 28 $true $stone
Save-Png $lvl 'Content\Aegis\UI\Select\T_LevelBtn.png'
$lvl.Dispose()

$slot = Draw-Frame 256 256 22 $false $stone
Save-Png $slot 'Content\Aegis\UI\Game\T_InventorySlot.png'
Save-Png $slot 'Content\Aegis\UI\Game\T_SkillSlot.png'
$slot.Dispose()

$drag = Draw-Frame 256 256 18 $false $stone
Save-Png $drag 'Content\Aegis\UI\Game\T_DragICO.png'
$drag.Dispose()

$range = Draw-BuildRange
Save-Png $range 'Content\Aegis\UI\Game\T_BuildRange.png'
$range.Dispose()

$cd = Draw-CDOverlay
Save-Png $cd 'Content\Aegis\UI\Game\T_CDOverlay.png'
$cd.Dispose()

}
if (Test-Group 'HUD') {
$gold = Draw-GoldCoin $stone
Save-Png $gold 'Content\Aegis\UI\Game\T_Gold.png'
$gold.Dispose()

$mark = Draw-Mark
Save-Png $mark 'Content\Aegis\UI\Hall\T_Mark.png'
$mark.Dispose()

foreach ($k in @('Keep', 'Tower', 'Monster')) {
  $pip = Draw-Pip $k
  Save-Png $pip "Content\Aegis\UI\Game\T_Pip_$k.png"
  $pip.Dispose()
}

$hudMap = @{
  'Content\Aegis\UI\Game\T_Ico_Death.png' = 'Death'
  'Content\Aegis\UI\Game\T_Ico_Kill.png' = 'Kill'
  'Content\Aegis\UI\Game\T_Ico_Time.png' = 'Time'
  'Content\Aegis\UI\Game\T_Ico_Lock.png' = 'Lock'
  'Content\Aegis\UI\Common\T_Ico_Close.png' = 'Close'
  'Content\Aegis\UI\Hall\T_Ico_Play.png' = 'Play'
  'Content\Aegis\UI\Hall\T_Ico_Pause.png' = 'Pause'
  'Content\Aegis\UI\Hall\T_Ico_Prev.png' = 'Prev'
  'Content\Aegis\UI\Hall\T_Ico_Next.png' = 'Next'
  'Content\Aegis\UI\Common\T_Check_Off.png' = 'CheckOff'
  'Content\Aegis\UI\Common\T_Check_On.png' = 'CheckOn'
  'Content\Aegis\UI\Game\T_SettingsBtn.png' = 'Settings'
}
foreach ($rel in $hudMap.Keys) {
  $ico = Draw-HudIcon $hudMap[$rel]
  Save-Png $ico $rel
  $ico.Dispose()
}

}
if (Test-Group 'VFX') {
foreach ($pair in @(
  @('SparkJade', 'Content\Aegis\VFX\T_SparkJade.png'),
  @('SparkGold', 'Content\Aegis\VFX\T_SparkGold.png'),
  @('ChipStone', 'Content\Aegis\VFX\T_ChipStone.png'),
  @('PuffBlood', 'Content\Aegis\VFX\T_PuffBlood.png')
)) {
  $v = Draw-Vfx $pair[0]
  Save-Png $v $pair[1]
  $v.Dispose()
}

}
if (Test-Group 'Discs') {
Punch-Circle 'Content\Aegis\Towers\Cannon\T_Icon.png'
Punch-Circle 'Content\Aegis\Skills\Player\T_Skill_Burst.png'
Punch-Circle 'Content\Aegis\Skills\Character\T_Skill_Cannon.png'

}
$stone.Dispose()
if ($Apply -and (Test-Path -LiteralPath $BackupDirectory)) { Write-Host "Originals saved in $BackupDirectory" }
Write-Host 'UI repair done'
