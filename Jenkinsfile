pipeline {
    agent any

    stages {
        stage('Checkout') {
            steps {
                checkout scm
            }
        }

        stage('Build') {
            steps {
                sh '''
                    cmake -S . -B build \
                        -DCMAKE_BUILD_TYPE=Debug \
                        -DENABLE_COVERAGE=ON
                    cmake --build build --parallel
                '''
            }
        }

        stage('Test') {
            steps {
                // --gtest_output=xml 让 gtest 输出 JUnit 格式报告
                sh './build/calculator_test --gtest_output=xml:test_results.xml'
            }
            post {
                always {
                    // Jenkins JUnit 插件解析测试报告，展示趋势图
                    junit 'test_results.xml'
                }
            }
        }

        stage('Coverage Report') {
            steps {
                sh '''
                    lcov --capture \
                         --directory build \
                         --output-file coverage.info \
                         --ignore-errors mismatch
                    lcov --remove coverage.info \
                         '*/googletest/*' '/usr/*' \
                         --output-file coverage_filtered.info
                    genhtml coverage_filtered.info \
                            --output-directory coverage_html
                '''
            }
            post {
                always {
                    // Jenkins HTML Publisher 插件展示覆盖率报告
                    publishHTML(target: [
                        allowMissing         : false,
                        alwaysLinkToLastBuild: true,
                        keepAll              : true,
                        reportDir            : 'coverage_html',
                        reportFiles          : 'index.html',
                        reportName           : 'Coverage Report'
                    ])
                }
            }
        }

        stage('SonarQube Analysis') {
            steps {
                // 需要在 Jenkins → Configure System 中配置 SonarQube Server
                withSonarQubeEnv('SonarQube') {
                    sh '''
                        sonar-scanner \
                            -Dsonar.projectKey=gtest-demo \
                            -Dsonar.projectName="GTest Demo" \
                            -Dsonar.sources=src \
                            -Dsonar.tests=tests \
                            -Dsonar.cfamily.compile-commands=build/compile_commands.json \
                            -Dsonar.coverageReportPaths=coverage_filtered.info
                    '''
                }
            }
        }
    }

    post {
        failure {
            echo "Build failed! Check test results and logs above."
        }
        success {
            echo "All tests passed!"
        }
    }
}
