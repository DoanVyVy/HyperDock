// Glow/Bloom Shader for HyperDock
// Creates a glowing effect around icons and UI elements

cbuffer GlowParams : register(b0)
{
    float4 glowColor;    // RGB + intensity
    float threshold;     // Brightness threshold for glow
    float intensity;     // Glow intensity multiplier
    float radius;        // Glow radius
};

Texture2D inputTexture : register(t0);
SamplerState linearSampler : register(s0);

struct VS_INPUT
{
    float4 pos : POSITION;
    float2 uv : TEXCOORD0;
};

struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

// Vertex Shader
PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output;
    output.pos = input.pos;
    output.uv = input.uv;
    return output;
}

// Extract bright areas for glow
float4 ExtractBright(float4 color)
{
    float brightness = dot(color.rgb, float3(0.299, 0.587, 0.114));
    float contribution = max(0, brightness - threshold);
    return color * contribution * intensity;
}

// Pixel Shader - Glow Effect
float4 PS(PS_INPUT input) : SV_Target
{
    float4 original = inputTexture.Sample(linearSampler, input.uv);
    float4 glow = float4(0.0, 0.0, 0.0, 0.0);

    // Sample surrounding pixels for glow
    const int samples = 8;
    const float angleStep = 6.28318530718 / samples; // 2 * PI / samples

    for (int i = 0; i < samples; i++)
    {
        float angle = angleStep * i;
        float2 offset = float2(cos(angle), sin(angle)) * radius;

        float4 sample = inputTexture.Sample(linearSampler, input.uv + offset);
        glow += ExtractBright(sample);
    }

    glow /= samples;
    glow *= glowColor;

    // Combine original with glow
    return original + glow;
}
