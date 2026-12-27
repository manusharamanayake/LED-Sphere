#include <Adafruit_NeoPixel.h>

#define LED_PIN     6
#define LED_COUNT   60

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Green color variations
uint32_t softGreen = strip.Color(0, 180, 0);
uint32_t brightGreen = strip.Color(0, 220, 0);
uint32_t forestGreen = strip.Color(0, 120, 0);
uint32_t limeGreen = strip.Color(50, 255, 0);
uint32_t emerald = strip.Color(0, 200, 50);
uint32_t mossGreen = strip.Color(30, 150, 0);

// Hemisphere spiral mapping
float spiralPositions[60][2];

void setup() {
  Serial.begin(9600);
  initializeSpiralMapping();
  strip.begin();
  strip.show();
  strip.setBrightness(120);
  randomSeed(analogRead(0));
}

void initializeSpiralMapping() {
  float centerX = 0.5;
  float centerY = 0.5;
  float maxRadius = 0.5;
  int turns = 4;
  
  for(int i = 0; i < LED_COUNT; i++) {
    float progress = (float)i / LED_COUNT;
    float angle = progress * turns * TWO_PI;
    float radius = progress * maxRadius;
    
    spiralPositions[i][0] = centerX + radius * cos(angle);
    spiralPositions[i][1] = centerY + radius * sin(angle);
    Serial.print(i);
    Serial.print(" - (");
    Serial.print(spiralPositions[i][0]);
    Serial.print(",");
    Serial.print(spiralPositions[i][1]);
    Serial.println(")");
 
  }
}

void loop() {
  // Selected smooth spiral animations
  spiralRipple(8000);
  spiralWave(7000);
  radialSweep(9000);
  vortexEffect(10000);
 // gentleSpiralChase(7500);
 //orbitingSpheres(8500);
  spiralBloom(9500);
  flowingSpiral(8000);
}

void spiralRipple(int duration) {
  unsigned long startTime = millis();
  float rippleTime = 0;
  
  while(millis() - startTime < duration) {
    rippleTime += 0.05;
    
    for(int i = 0; i < LED_COUNT; i++) {
      float x = spiralPositions[i][0];
      float y = spiralPositions[i][1];
      
      float dx = x - 0.5;
      float dy = y - 0.5;
      float distance = sqrt(dx*dx + dy*dy);
      
      // Gentle ripples moving outward
      float ripple = sin(distance * 15 - rippleTime) * 0.4 + 0.6;
      float falloff = 1.0 - distance * 0.7;
      
      float intensity = ripple * falloff;
      if(intensity < 0) intensity = 0;
      
      int greenValue = 200 * intensity;
      strip.setPixelColor(i, strip.Color(0, greenValue, 0));
    }
    strip.show();
    delay(40);
  }
}

void spiralWave(int duration) {
  unsigned long startTime = millis();
  float wavePhase = 0;
  
  while(millis() - startTime < duration) {
    wavePhase += 0.06;
    
    for(int i = 0; i < LED_COUNT; i++) {
      float progress = (float)i / LED_COUNT;
      float angle = progress * 5 * TWO_PI;
      
      // Wave traveling along the spiral
      float wave = sin(angle * 2 + wavePhase) * 0.5 + 0.5;
      float radialWave = sin(progress * 8 + wavePhase * 0.8) * 0.3 + 0.7;
      
      float intensity = wave * radialWave;
      
      int greenValue = 180 * intensity;
      strip.setPixelColor(i, strip.Color(0, greenValue, 0));
    }
    strip.show();
    delay(50);
  }
}

void radialSweep(int duration) {
  unsigned long startTime = millis();
  float sweepAngle = 0;
  
  while(millis() - startTime < duration) {
    strip.clear();
    sweepAngle += 0.03;
    
    for(int i = 0; i < LED_COUNT; i++) {
      float x = spiralPositions[i][0] - 0.5;
      float y = spiralPositions[i][1] - 0.5;
      
      float ledAngle = atan2(y, x);
      if(ledAngle < 0) ledAngle += TWO_PI;
      
      // Wide gentle sweep
      float angleDiff = abs(ledAngle - sweepAngle);
      if(angleDiff > PI) angleDiff = TWO_PI - angleDiff;
      
      float sectorWidth = PI / 3; // 60 degree sweep
      if(angleDiff < sectorWidth) {
        float intensity = 1.0 - (angleDiff / sectorWidth);
        float distance = sqrt(x*x + y*y) * 2;
        
        intensity *= (1.0 - distance * 0.4);
        intensity = intensity * intensity;
        
        int greenValue = 220 * intensity;
        strip.setPixelColor(i, strip.Color(0, greenValue, 0));
      }
    }
    strip.show();
    delay(60);
  }
}

void vortexEffect(int duration) {
  unsigned long startTime = millis();
  float vortexTime = 0;
  
  while(millis() - startTime < duration) {
    vortexTime += 0.04;
    
    for(int i = 0; i < LED_COUNT; i++) {
      float progress = (float)i / LED_COUNT;
      float angle = progress * 6 * TWO_PI;
      
      // Vortex spinning effect
      float vortex = sin(angle - vortexTime * 1.5) * 0.5 + 0.5;
      float radial = 1.0 - progress; // Brighter toward center
      
      float intensity = vortex * radial;
      
      // Create trailing effect by lighting every other LED
      if(i % 2 == (int(vortexTime * 2) % 2)) {
        int greenValue = 190 * intensity;
        strip.setPixelColor(i, strip.Color(0, greenValue, 0));
      } else {
        strip.setPixelColor(i, strip.Color(0, 0, 0));
      }
    }
    strip.show();
    delay(70);
  }
}

void gentleSpiralChase(int duration) {
  unsigned long startTime = millis();
  int chaseHead = 0;
  int chaseLength = 12;
  
  while(millis() - startTime < duration) {
    strip.clear();
    
    // Gentle chasing light along spiral
    for(int i = 0; i < chaseLength; i++) {
      int pos = (chaseHead + i) % LED_COUNT;
      float intensity = 1.0 - (float)i / chaseLength;
      intensity = intensity * intensity; // Smooth falloff
      
      // Color changes along the chase
      uint32_t chaseColor;
      if(i < 4) chaseColor = brightGreen;
      else if(i < 8) chaseColor = emerald;
      else chaseColor = softGreen;
      
      int baseGreen = (chaseColor >> 8) & 0xFF;
      int greenValue = baseGreen * intensity;
      strip.setPixelColor(pos, strip.Color(0, greenValue, 0));
    }
    
    chaseHead = (chaseHead + 1) % LED_COUNT;
    strip.show();
    delay(80);
  }
}

void orbitingSpheres(int duration) {
  unsigned long startTime = millis();
  float orbit1 = 0, orbit2 = PI, orbit3 = PI/2;
  
  while(millis() - startTime < duration) {
    strip.clear();
    
    orbit1 += 0.02;
    orbit2 += 0.025;
    orbit3 += 0.018;
    
    // Three orbiting spheres
    for(int sphere = 0; sphere < 3; sphere++) {
      float orbitAngle;
      uint32_t sphereColor;
      float orbitSpeed;
      
      switch(sphere) {
        case 0: 
          orbitAngle = orbit1; 
          sphereColor = brightGreen;
          orbitSpeed = 1.0;
          break;
        case 1: 
          orbitAngle = orbit2; 
          sphereColor = emerald;
          orbitSpeed = 1.2;
          break;
        case 2: 
          orbitAngle = orbit3; 
          sphereColor = limeGreen;
          orbitSpeed = 0.8;
          break;
      }
      
      // Calculate sphere position
      float sphereRadius = 0.3;
      float sphereX = 0.5 + cos(orbitAngle) * sphereRadius;
      float sphereY = 0.5 + sin(orbitAngle) * sphereRadius;
      
      // Light LEDs near sphere position
      for(int i = 0; i < LED_COUNT; i++) {
        float dx = spiralPositions[i][0] - sphereX;
        float dy = spiralPositions[i][1] - sphereY;
        float distance = sqrt(dx*dx + dy*dy);
        
        if(distance < 0.15) { // Sphere radius
          float intensity = 1.0 - (distance / 0.15);
          intensity = intensity * intensity;
          
          int baseGreen = (sphereColor >> 8) & 0xFF;
          int greenValue = baseGreen * intensity;
          
          // Blend with existing
          uint32_t current = strip.getPixelColor(i);
          int currentGreen = (current >> 8) & 0xFF;
          int newGreen = max(currentGreen, greenValue);
          strip.setPixelColor(i, strip.Color(0, newGreen, 0));
        }
      }
    }
    
    strip.show();
    delay(65);
  }
}

void spiralBloom(int duration) {
  unsigned long startTime = millis();
  
  while(millis() - startTime < duration) {
    // Gentle blooming and closing
    float bloomProgress = (millis() % 12000) / 12000.0;
    float bloomState;
    
    if(bloomProgress < 0.5) {
      bloomState = bloomProgress * 2; // Opening
    } else {
      bloomState = 2.0 - (bloomProgress * 2); // Closing
    }
    
    for(int i = 0; i < LED_COUNT; i++) {
      float ledProgress = (float)i / LED_COUNT;
      
      if(ledProgress <= bloomState) {
        float fade = 1.0 - (bloomState - ledProgress);
        if(fade < 0.2) fade = 0.2;
        
        // Add spiral pattern to the bloom
        float spiralEffect = sin(ledProgress * 8 * TWO_PI) * 0.2 + 0.8;
        
        int greenValue = 170 * fade * spiralEffect;
        strip.setPixelColor(i, strip.Color(0, greenValue, 0));
      } else {
        strip.setPixelColor(i, strip.Color(0, 0, 0));
      }
    }
    strip.show();
    delay(70);
  }
}

void flowingSpiral(int duration) {
  unsigned long startTime = millis();
  float flowTime = 0;
  
  while(millis() - startTime < duration) {
    flowTime += 0.04;
    
    for(int i = 0; i < LED_COUNT; i++) {
      float progress = (float)i / LED_COUNT;
      float spiralAngle = progress * 4 * TWO_PI;
      
      // Flowing pattern along spiral
      float flow1 = sin(spiralAngle * 1.5 + flowTime);
      float flow2 = cos(spiralAngle * 2.0 + flowTime * 1.3);
      float flow3 = sin(progress * 10 + flowTime * 0.7);
      
      float combinedFlow = (flow1 + flow2 + flow3) / 3.0;
      float intensity = (combinedFlow + 1.0) * 0.5;
      
      // Only light up flowing peaks
      if(intensity > 0.6) {
        intensity = (intensity - 0.6) * 2.5;
        int greenValue = 160 * intensity;
        strip.setPixelColor(i, strip.Color(0, greenValue, 0));
      } else {
        strip.setPixelColor(i, strip.Color(0, 0, 0));
      }
    }
    strip.show();
    delay(55);
  }
}
