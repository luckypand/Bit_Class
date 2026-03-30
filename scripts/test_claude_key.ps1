$ErrorActionPreference = 'Stop'

if ([string]::IsNullOrWhiteSpace($env:ANTHROPIC_API_KEY)) {
    Write-Host '[FAIL] 未检测到环境变量 ANTHROPIC_API_KEY' -ForegroundColor Red
    Write-Host '请先在系统或终端中设置 API Key，再重试。' -ForegroundColor Yellow
    exit 1
}

$headers = @{
    'x-api-key' = $env:ANTHROPIC_API_KEY
    'anthropic-version' = '2023-06-01'
    'content-type' = 'application/json'
}

$body = @{
    model = 'claude-3-5-haiku-latest'
    max_tokens = 20
    messages = @(
        @{
            role = 'user'
            content = '只回复 OK'
        }
    )
} | ConvertTo-Json -Depth 10

try {
    $response = Invoke-RestMethod -Uri 'https://api.anthropic.com/v1/messages' -Method Post -Headers $headers -Body $body
    $text = ($response.content | Where-Object { $_.type -eq 'text' } | Select-Object -ExpandProperty text -First 1)

    Write-Host '[PASS] Claude API 请求成功，Key 生效。' -ForegroundColor Green
    if (-not [string]::IsNullOrWhiteSpace($text)) {
        Write-Host ("模型回复: {0}" -f $text) -ForegroundColor Cyan
    }
    exit 0
}
catch {
    $statusCode = $null
    $raw = $_.Exception.Response
    if ($null -ne $raw -and $raw.StatusCode) {
        $statusCode = [int]$raw.StatusCode
    }

    if ($statusCode -eq 401) {
        Write-Host '[FAIL] 401 Unauthorized: Key 无效或写错。' -ForegroundColor Red
    }
    elseif ($statusCode -eq 403) {
        Write-Host '[FAIL] 403 Forbidden: 账号权限或项目策略限制。' -ForegroundColor Red
    }
    elseif ($statusCode -eq 429) {
        Write-Host '[FAIL] 429 Too Many Requests: 额度不足或请求过频。' -ForegroundColor Red
    }
    else {
        $statusText = 'unknown'
        if ($null -ne $statusCode) {
            $statusText = [string]$statusCode
        }
        Write-Host ("[FAIL] 请求失败，状态码: {0}" -f $statusText) -ForegroundColor Red
    }

    Write-Host ("错误信息: {0}" -f $_.Exception.Message) -ForegroundColor Yellow
    exit 1
}
