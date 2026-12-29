pipeline {
    agent any

    stages {
        stage('Configure') {
            steps {
                sh 'cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release'
            }
        }

        stage('Build') {
            steps {
                sh 'cmake --build build'
            }
        }

        stage('Test') {
            steps {
                sh 'ctest --test-dir build --output-on-failure --output-junit results.xml'
            }
        }
    }

    post {
        always {
            junit 'build/results.xml'
        }
    }
}