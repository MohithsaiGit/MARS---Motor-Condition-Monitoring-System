#pragma once
#include <cstdarg>
namespace Eloquent {
    namespace ML {
        namespace Port {
            class DecisionTree {
                public:
                    /**
                    * Predict class for features vector
                    */
                    int predict(float *x) {
                        if (x[4] <= 3.0258500576019287) {
                            if (x[1] <= 6.574000120162964) {
                                if (x[7] <= 33.75) {
                                    if (x[5] <= 0.2929000109434128) {
                                        if (x[5] <= 0.2452000007033348) {
                                            if (x[5] <= 0.11680000275373459) {
                                                return 3;
                                            }

                                            else {
                                                return 2;
                                            }
                                        }

                                        else {
                                            if (x[3] <= 2.7985999584198) {
                                                return 0;
                                            }

                                            else {
                                                return 0;
                                            }
                                        }
                                    }

                                    else {
                                        if (x[2] <= 2.7345499992370605) {
                                            if (x[7] <= 32.75) {
                                                return 0;
                                            }

                                            else {
                                                return 2;
                                            }
                                        }

                                        else {
                                            return 0;
                                        }
                                    }
                                }

                                else {
                                    return 2;
                                }
                            }

                            else {
                                return 3;
                            }
                        }

                        else {
                            if (x[3] <= 18.690849781036377) {
                                if (x[1] <= 6.801750183105469) {
                                    if (x[4] <= 3.1830999851226807) {
                                        if (x[5] <= 0.2654999941587448) {
                                            if (x[1] <= 0.7098999917507172) {
                                                return 3;
                                            }

                                            else {
                                                return 1;
                                            }
                                        }

                                        else {
                                            return 1;
                                        }
                                    }

                                    else {
                                        if (x[7] <= 33.25) {
                                            return 3;
                                        }

                                        else {
                                            return 1;
                                        }
                                    }
                                }

                                else {
                                    return 3;
                                }
                            }

                            else {
                                if (x[1] <= 0.4506999999284744) {
                                    return 1;
                                }

                                else {
                                    return 3;
                                }
                            }
                        }
                    }

                protected:
                };
            }
        }
    }