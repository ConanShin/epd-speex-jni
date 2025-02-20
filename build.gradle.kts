plugins {
    id("java")
    id("application")
}

group = "org.example"
version = "1.0-SNAPSHOT"

repositories {
    mavenCentral()
}

dependencies {
    testImplementation(platform("org.junit:junit-bom:5.9.1"))
    testImplementation("org.junit.jupiter:junit-jupiter")

    implementation(files("lib/endpointdetector.jar"))
}

sourceSets {
    main {
        java {
            srcDirs("src/main/java")
        }
        resources {
            srcDirs("src/jniLibs")
        }
    }
}

tasks.register<Copy>("copyJniLibs") {
    from("src/main/jniLibs")
    into("${buildDir}/libs/jni")
    include("**/*.so")
    include("**/*.dylib")
}

tasks.named("processResources") {
    dependsOn("copyJniLibs")
}

tasks.withType<JavaExec> {
    systemProperty("java.library.path", "${buildDir}/libs/jni")
    jvmArgs = listOf("-Djava.library.path=${buildDir}/libs/jni")
}

tasks.test {
    useJUnitPlatform()
}